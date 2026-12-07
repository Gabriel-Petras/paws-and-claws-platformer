#!/usr/bin/env python3
"""Regenerate the Qt metadata from the contents of ``Resources/``.

``Resources/`` is the single source of truth. This script scans it and rewrites
the generated files:

    Res/assets.qrc                            Qt resource list
    src/ui/asset_library/eAsset.h             ``enum class eAsset``
    src/ui/asset_library/AssetLibrary.h       ``eAsset`` -> resource path map
    src/ui/asset_library/eStyle.h             ``enum class eStyle``
    src/ui/asset_library/StyleLibrary.h       ``eStyle`` -> resource path map
    src/ui/asset_library/eSound.h             ``enum class eSound``
    src/ui/asset_library/SoundLibrary.h       ``eSound`` -> resource path map
    src/ui/asset_library/eFont.h              ``enum class eFont``
    src/ui/asset_library/FontLibrary.h        ``eFont`` -> resource path map

Image assets come from ``Resources/Backgrounds``, ``Resources/Characters`` and
``Resources/Tiles``. Styles come from ``Resources/Styles``, sounds from
``Resources/Music`` (plus audio files directly in ``Resources/``) and fonts from
``Resources/Fonts``.

Auto-generated sprite frames with names such as ``tile-01.png``,
``tile_0004.png`` or ``tile27.png`` are ignored by the image library and the
``.qrc``. Rename a sprite to a descriptive name to include it.

To add, rename or remove an asset, just change the files under ``Resources/``
and run:

    python gen_assets.py

Only the map literal inside the library headers is regenerated. The rest of
those headers is left untouched, so hand-written methods and includes survive.
If a library header does not exist yet, a minimal class is created.

Use ``--dry-run`` to preview and ``--check`` (e.g. in CI) to fail when the
generated files are out of date.

Naming rule for enum values:

    <DIRECTORY PREFIX><PASCAL CASE FILE NAME>

``Tiles`` and the per-category directories (``Styles``, ``Fonts``, ``Music``,
``Sounds``) use an empty prefix, so ``block.png`` becomes ``Block`` and
``mainmenu.qss`` becomes ``Mainmenu``. Other image directories use their own
PascalCased name, e.g. ``Backgrounds/forest.png`` becomes
``BackgroundsForest``.

Requires Python 3.8+. Standard library only.
"""

from __future__ import annotations

import argparse
import os
import re
import sys
import tempfile
from collections import OrderedDict
from dataclasses import dataclass
from pathlib import Path, PurePosixPath
from typing import Dict, FrozenSet, Iterable, List, Optional, Sequence, Tuple

# ---------------------------------------------------------------------------
# Configuration
# ---------------------------------------------------------------------------

PROJECT_ROOT = Path(__file__).resolve().parent

#: Folder that holds the actual asset files (source of truth).
ASSETS_DIR = PROJECT_ROOT / "Resources"

#: Generated files.
QRC_PATH = PROJECT_ROOT / "Res" / "assets.qrc"
ASSET_ENUM_PATH = PROJECT_ROOT / "src" / "ui" / "asset_library" / "eAsset.h"
ASSET_LIBRARY_PATH = PROJECT_ROOT / "src" / "ui" / "asset_library" / "AssetLibrary.h"
STYLE_ENUM_PATH = PROJECT_ROOT / "src" / "ui" / "asset_library" / "eStyle.h"
STYLE_LIBRARY_PATH = PROJECT_ROOT / "src" / "ui" / "asset_library" / "StyleLibrary.h"
SOUND_ENUM_PATH = PROJECT_ROOT / "src" / "ui" / "asset_library" / "eSound.h"
SOUND_LIBRARY_PATH = PROJECT_ROOT / "src" / "ui" / "asset_library" / "SoundLibrary.h"
FONT_ENUM_PATH = PROJECT_ROOT / "src" / "ui" / "asset_library" / "eFont.h"
FONT_LIBRARY_PATH = PROJECT_ROOT / "src" / "ui" / "asset_library" / "FontLibrary.h"

#: Prefix used inside ``<qresource>``. Resource paths become ``:/<alias>``.
QRC_RESOURCE_PREFIX = "/"

#: Directories and extensions used for each generated library.
IMAGE_DIRS = ("Backgrounds", "Characters", "Tiles")
IMAGE_EXTENSIONS = frozenset({".png", ".jpg", ".jpeg", ".webp", ".bmp", ".gif", ".svg", ".ico"})
STYLE_DIRS = ("Styles",)
STYLE_EXTENSIONS = frozenset({".qss", ".css"})
SOUND_DIRS = ("Music", "Sounds")
SOUND_EXTENSIONS = frozenset({".mp3", ".wav", ".ogg", ".flac", ".m4a", ".aac"})
FONT_DIRS = ("Fonts",)
FONT_EXTENSIONS = frozenset({".ttf", ".otf"})

#: Sprite frames matching these stems are ignored by the image library and the
#: ``.qrc``. Default: auto-generated frame dumps such as ``tile-01``,
#: ``tile_0004`` or ``tile27``. Rename a sprite to include it.
SPRITE_IGNORE_PATTERNS = (re.compile(r"^tile[-_]?\d+$", re.IGNORECASE),)

#: Never referenced by the ``.qrc`` (editable source files, editor junk, ...).
SKIP_EXTENSIONS = {".psd", ".xcf", ".kra", ".aseprite", ".ase", ".db", ".tmp", ".bak", ".orig"}

#: Directories that are always ignored.
SKIP_DIR_NAMES = {"__pycache__", ".git", ".svn", ".idea", ".vs"}

#: Per-directory prefix for enum names. Directories not listed get their own
#: PascalCased name, so a new image folder works without touching this script.
IMAGE_DIR_PREFIXES: Dict[str, str] = {"Tiles": ""}
STYLE_DIR_PREFIXES: Dict[str, str] = {"Styles": ""}
SOUND_DIR_PREFIXES: Dict[str, str] = {"Music": "", "Sounds": ""}
FONT_DIR_PREFIXES: Dict[str, str] = {"Fonts": ""}

#: Header comment written into every generated file.
GENERATED_BANNER = (
    "// Generated by gen_assets.py from the contents of Resources/ - do not edit by hand.\n"
    "// Add or remove files under Resources/ and run: python gen_assets.py\n"
)

# ---------------------------------------------------------------------------
# Data model
# ---------------------------------------------------------------------------


@dataclass(frozen=True)
class Asset:
    """One file found under ``Resources/``."""

    alias: str                 # e.g. "Tiles/block-top-left.png"
    source: Path               # absolute path on disk
    group: str                 # top-level directory, "" for files at the root
    enum_name: str = ""        # empty when the file is qrc-only

    @property
    def is_enum_asset(self) -> bool:
        return bool(self.enum_name)

    @property
    def resource_path(self) -> str:
        return f":/{self.alias}"


@dataclass(frozen=True)
class Category:
    """One generated enum + library pair."""

    name: str
    dirs: Tuple[str, ...]
    extensions: FrozenSet[str]
    enum_class: str
    enum_path: Path
    enum_guard: str
    library_class: str
    library_path: Path
    library_guard: str
    map_name: str
    getter_name: str
    prefixes: Dict[str, str]
    include_root: bool = False
    create_library: bool = False
    ignore_patterns: Tuple[re.Pattern, ...] = ()


class GenerationError(Exception):
    """A problem the user has to fix by editing files or the script config."""


# ---------------------------------------------------------------------------
# Discovery
# ---------------------------------------------------------------------------


def natural_key(text: str) -> Tuple[Tuple[int, object], ...]:
    """Sort key that orders ``tile_0009`` before ``tile_0010``."""
    parts = re.split(r"(\d+)", text)
    return tuple((0, int(part)) if part.isdigit() else (1, part.casefold()) for part in parts if part)


def to_pascal(text: str) -> str:
    """``block-top-left`` -> ``BlockTopLeft``, ``block-center1`` -> ``BlockCenter1``."""
    out: List[str] = []
    for token in re.split(r"[^0-9A-Za-z]+", text):
        if not token:
            continue
        out.append(token if token[0].isdigit() else token[0].upper() + token[1:])
    return "".join(out)


def build_enum_name(alias: str, prefixes: Dict[str, str]) -> str:
    """Derive an enum value name for a resource alias."""
    path = PurePosixPath(alias)
    top_dir = path.parts[0] if len(path.parts) > 1 else ""
    prefix = prefixes.get(top_dir, to_pascal(top_dir) if top_dir else "")
    name = prefix + to_pascal(path.stem)

    if not name:
        raise GenerationError(
            f"cannot derive a C++ identifier from '{alias}'. "
            "Rename the file so it contains at least one letter or digit."
        )
    if name[0].isdigit():
        # C++ identifiers cannot start with a digit.
        name = f"Asset{name}"
    if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", name):
        raise GenerationError(
            f"derived identifier '{name}' for '{alias}' is not a valid C++ identifier."
        )
    return name


def iter_source_files(base: Path, recursive: bool, warnings: List[str]) -> Iterable[Path]:
    """Yield files below ``base``, skipping hidden entries and editor junk."""
    if not base.is_dir():
        return

    if not recursive:
        for child in sorted(base.iterdir(), key=lambda p: natural_key(p.name)):
            if child.is_file():
                if child.name.startswith("."):
                    warnings.append(
                        f"skipped hidden file: {child.relative_to(ASSETS_DIR).as_posix()}"
                    )
                    continue
                yield child
        return

    for root, dirs, names in os.walk(base):
        dirs[:] = [d for d in sorted(dirs) if not d.startswith(".") and d not in SKIP_DIR_NAMES]
        for name in sorted(names):
            if name.startswith("."):
                warnings.append(
                    f"skipped hidden file: {Path(root, name).relative_to(ASSETS_DIR).as_posix()}"
                )
                continue
            yield Path(root) / name


def discover_resources() -> Tuple[List[Asset], List[str]]:
    """Scan all of ``Resources/`` for the ``.qrc``."""
    if not ASSETS_DIR.is_dir():
        raise GenerationError(f"asset directory not found: {ASSETS_DIR}")

    warnings: List[str] = []
    resources: List[Asset] = []
    for source in iter_source_files(ASSETS_DIR, True, warnings):
        ext = source.suffix.lower()
        if ext in SKIP_EXTENSIONS:
            warnings.append(
                f"skipped '{source.relative_to(ASSETS_DIR).as_posix()}' "
                f"(excluded extension '{ext}')"
            )
            continue

        if ext in IMAGE_EXTENSIONS and any(
            pattern.match(source.stem) for pattern in SPRITE_IGNORE_PATTERNS
        ):
            continue

        alias = source.relative_to(ASSETS_DIR).as_posix()
        parts = PurePosixPath(alias).parts
        group = parts[0] if len(parts) > 1 else ""
        resources.append(Asset(alias=alias, source=source, group=group))

    resources.sort(key=lambda asset: natural_key(asset.alias))
    return resources, warnings


def discover_category(category: Category, warnings: List[str]) -> List[Asset]:
    """Scan the source directories for one generated library."""
    bases: List[Tuple[Path, bool]] = []
    if category.include_root:
        bases.append((ASSETS_DIR, False))
    for directory in category.dirs:
        base = ASSETS_DIR / directory
        if base.is_dir():
            bases.append((base, True))
        else:
            warnings.append(f"directory not found: {base.relative_to(PROJECT_ROOT).as_posix()}")

    assets: List[Asset] = []
    for base, recursive in bases:
        for source in iter_source_files(base, recursive, warnings):
            if source.suffix.lower() not in category.extensions:
                continue
            if any(pattern.match(source.stem) for pattern in category.ignore_patterns):
                continue

            alias = source.relative_to(ASSETS_DIR).as_posix()
            parts = PurePosixPath(alias).parts
            group = parts[0] if len(parts) > 1 else ""
            assets.append(
                Asset(
                    alias=alias,
                    source=source,
                    group=group,
                    enum_name=build_enum_name(alias, category.prefixes),
                )
            )

    assets.sort(key=lambda asset: natural_key(asset.alias))
    return assets


def check_enum_names(assets: Sequence[Asset], enum_class: str) -> None:
    """Fail loudly on duplicate enum names instead of emitting bad C++."""
    by_name: Dict[str, List[str]] = {}
    for asset in assets:
        if asset.is_enum_asset:
            by_name.setdefault(asset.enum_name, []).append(asset.alias)

    duplicates = {name: aliases for name, aliases in by_name.items() if len(aliases) > 1}
    if not duplicates:
        if "NotSet" in by_name:
            duplicates = {"NotSet": by_name["NotSet"]}
        else:
            return

    lines = []
    for name in sorted(duplicates):
        aliases = ", ".join(duplicates[name])
        lines.append(f"  {name}: {aliases}")
    raise GenerationError(
        f"these files map to the same {enum_class} name:\n"
        + "\n".join(lines)
        + "\n\nRename one of the files or add a per-directory prefix in gen_assets.py."
    )


def group_assets(assets: Sequence[Asset]) -> "OrderedDict[str, List[Asset]]":
    """Group enum assets by top-level directory, in a stable order."""
    groups: Dict[str, List[Asset]] = {}
    for asset in assets:
        if asset.is_enum_asset:
            groups.setdefault(asset.group, []).append(asset)

    ordered: "OrderedDict[str, List[Asset]]" = OrderedDict()
    for group in sorted(groups, key=natural_key):
        ordered[group] = sorted(groups[group], key=lambda a: natural_key(a.enum_name))
    return ordered


# ---------------------------------------------------------------------------
# Rendering
# ---------------------------------------------------------------------------


def xml_escape(text: str) -> str:
    return (
        text.replace("&", "&amp;")
        .replace("<", "&lt;")
        .replace(">", "&gt;")
        .replace('"', "&quot;")
    )


def render_qrc(resources: Sequence[Asset]) -> str:
    """Build ``Res/assets.qrc``."""
    relative_dir = os.path.relpath(ASSETS_DIR, QRC_PATH.parent).replace(os.sep, "/")
    lines = [
        "<RCC>",
        f'  <qresource prefix="{xml_escape(QRC_RESOURCE_PREFIX)}">',
    ]
    for asset in resources:
        lines.append(
            f'    <file alias="{xml_escape(asset.alias)}">'
            f'{xml_escape(relative_dir + "/" + asset.alias)}</file>'
        )
    lines += ["  </qresource>", "</RCC>", ""]
    return "\n".join(lines)


def render_enum_header(category: Category, groups: "OrderedDict[str, List[Asset]]") -> str:
    """Build one ``eXxx.h`` enum header."""
    lines = [
        GENERATED_BANNER.rstrip(),
        "",
        f"#ifndef {category.enum_guard}",
        f"#define {category.enum_guard}",
        "",
        f"enum class {category.enum_class} {{",
        "    NotSet = 0,",
    ]

    for group, assets in groups.items():
        lines.append("")
        lines.append(f"    // {group or 'Root'}")
        lines.extend(f"    {asset.enum_name}," for asset in assets)

    lines += ["};", "", "#endif", ""]
    return "\n".join(lines)


def render_map_block(category: Category, groups: "OrderedDict[str, List[Asset]]", indent: str = "    ") -> str:
    """Render only the ``QMap`` literal used inside a library header."""
    assets = [asset for items in groups.values() for asset in items]
    inner = indent + "    "

    lines = [
        f"{indent}const inline static QMap<{category.enum_class}, QString> "
        f"{category.map_name} = QMap<{category.enum_class}, QString>{{"
    ]

    if assets:
        width = max(
            len(f"{category.enum_class}::{asset.enum_name},") for asset in assets
        )

        def emit(asset: Asset) -> str:
            field = f"{category.enum_class}::{asset.enum_name},"
            value = f'QString(":/{asset.alias}")'
            return f"{inner}{{ {field}{' ' * (width - len(field) + 1)}{value}}},"

        for index, items in enumerate(groups.values()):
            if index:
                lines.append("")
            lines.extend(emit(asset) for asset in items)

    lines.append(f"{indent}}};")
    return "\n".join(lines)


def render_new_library_header(category: Category, groups: "OrderedDict[str, List[Asset]]") -> str:
    """Build a minimal library header when it does not exist yet."""
    map_block = render_map_block(category, groups)
    lines = [
        GENERATED_BANNER.rstrip(),
        "",
        f"#ifndef {category.library_guard}",
        f"#define {category.library_guard}",
        "",
        '#include "QMap"',
        '#include "QString"',
        f'#include "{category.enum_path.name}"',
        "",
        f"class {category.library_class} {{",
        "private:",
        map_block,
        "",
        "public:",
        f"    static QString {category.getter_name}({category.enum_class} value) {{",
        f"        return {category.map_name}.value(value);",
        "    }",
        "};",
        "",
        "#endif",
        "",
    ]
    return "\n".join(lines)


# ---------------------------------------------------------------------------
# Writing
# ---------------------------------------------------------------------------


def replace_map_block(text: str, map_name: str, block: str) -> Optional[str]:
    """Replace only the ``const inline static QMap<...> map_name ...`` literal."""
    lines = text.splitlines()
    start: Optional[int] = None
    for index, line in enumerate(lines):
        if "const inline static QMap<" in line and map_name in line:
            start = index
            break
    if start is None:
        return None

    end: Optional[int] = None
    for index in range(start, len(lines)):
        if lines[index].strip() == "};":
            end = index
            break
    if end is None:
        return None

    rendered = lines[:start] + block.splitlines() + lines[end + 1:]
    result = "\n".join(rendered)
    if text.endswith("\n"):
        result += "\n"
    return result


def build_library_header(category: Category, groups: "OrderedDict[str, List[Asset]]") -> str:
    """Return the new library header, preserving everything outside the map."""
    map_block = render_map_block(category, groups)
    if category.library_path.is_file():
        original = category.library_path.read_text(encoding="utf-8")
        updated = replace_map_block(original, category.map_name, map_block)
        if updated is None:
            raise GenerationError(
                f"could not find the '{category.map_name}' map literal in "
                f"{category.library_path.relative_to(PROJECT_ROOT)}"
            )
        return updated

    if not category.create_library:
        raise GenerationError(
            f"library header not found: {category.library_path.relative_to(PROJECT_ROOT)}"
        )
    return render_new_library_header(category, groups)


def write_if_changed(path: Path, content: str) -> bool:
    """Write ``content`` to ``path`` unless it is already identical."""
    encoded = content.encode("utf-8")
    if path.is_file() and path.read_bytes() == encoded:
        return False

    path.parent.mkdir(parents=True, exist_ok=True)
    fd, tmp_name = tempfile.mkstemp(dir=str(path.parent), prefix=path.name + ".", suffix=".tmp")
    try:
        with os.fdopen(fd, "wb") as handle:
            handle.write(encoded)
        os.replace(tmp_name, path)
    except BaseException:
        Path(tmp_name).unlink(missing_ok=True)
        raise
    return True


# ---------------------------------------------------------------------------
# Change reporting
# ---------------------------------------------------------------------------

ENUM_NAME_PATTERN = re.compile(r"^\s{4}([A-Za-z_]\w*)\s*(?:=\s*-?\d+)?\s*,\s*$", re.MULTILINE)


def read_previous_enum_names(path: Path) -> Optional[List[str]]:
    """Names from the last generated header, used to report what changed."""
    if not path.is_file():
        return None
    text = path.read_text(encoding="utf-8")
    if not text.startswith("// Generated by gen_assets.py"):
        return None
    return ENUM_NAME_PATTERN.findall(text)


def report_enum_diff(previous: Optional[Sequence[str]], current: Sequence[str], label: str) -> None:
    if not previous:
        return
    added = [name for name in current if name not in set(previous)]
    removed = [name for name in previous if name not in set(current)]
    if added:
        print(f"  {label} added {len(added)}: {', '.join(added[:8])}" + (" ..." if len(added) > 8 else ""))
    if removed:
        print(f"  {label} removed {len(removed)}: {', '.join(removed[:8])}" + (" ..." if len(removed) > 8 else ""))
        print(f"  note: code that still references removed {label} values will fail to compile.")


# ---------------------------------------------------------------------------
# Entry point
# ---------------------------------------------------------------------------


def build_categories() -> List[Category]:
    """Describe every generated enum/library pair."""
    sound_dirs = tuple(name for name in SOUND_DIRS if (ASSETS_DIR / name).is_dir())
    return [
        Category(
            name="image",
            dirs=IMAGE_DIRS,
            extensions=IMAGE_EXTENSIONS,
            enum_class="eAsset",
            enum_path=ASSET_ENUM_PATH,
            enum_guard="E_ASSET_H",
            library_class="AssetLibrary",
            library_path=ASSET_LIBRARY_PATH,
            library_guard="ASSET_LIBRARY_H",
            map_name="eAssetToQPixmap",
            getter_name="getAsset",
            prefixes=IMAGE_DIR_PREFIXES,
            ignore_patterns=SPRITE_IGNORE_PATTERNS,
        ),
        Category(
            name="style",
            dirs=STYLE_DIRS,
            extensions=STYLE_EXTENSIONS,
            enum_class="eStyle",
            enum_path=STYLE_ENUM_PATH,
            enum_guard="E_STYLE_H",
            library_class="StyleLibrary",
            library_path=STYLE_LIBRARY_PATH,
            library_guard="STYLE_LIBRARY_H",
            map_name="eStyleToQString",
            getter_name="getStyle",
            prefixes=STYLE_DIR_PREFIXES,
            create_library=True,
        ),
        Category(
            name="sound",
            dirs=sound_dirs,
            extensions=SOUND_EXTENSIONS,
            enum_class="eSound",
            enum_path=SOUND_ENUM_PATH,
            enum_guard="E_SOUND_H",
            library_class="SoundLibrary",
            library_path=SOUND_LIBRARY_PATH,
            library_guard="SOUND_LIBRARY_H",
            map_name="eSoundToQString",
            getter_name="getSound",
            prefixes=SOUND_DIR_PREFIXES,
            include_root=True,
            create_library=True,
        ),
        Category(
            name="font",
            dirs=FONT_DIRS,
            extensions=FONT_EXTENSIONS,
            enum_class="eFont",
            enum_path=FONT_ENUM_PATH,
            enum_guard="E_FONT_H",
            library_class="FontLibrary",
            library_path=FONT_LIBRARY_PATH,
            library_guard="FONT_LIBRARY_H",
            map_name="eFontToQString",
            getter_name="getFont",
            prefixes=FONT_DIR_PREFIXES,
            create_library=True,
        ),
    ]


def parse_args(argv: Optional[Sequence[str]]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Regenerate assets.qrc, eAsset.h, AssetLibrary.h and the style/sound/font libraries "
                    "from Resources/.",
    )
    parser.add_argument(
        "--check",
        action="store_true",
        help="do not write; exit with code 1 when the generated files are out of date",
    )
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="show which files would change without writing anything",
    )
    return parser.parse_args(argv)


def main(argv: Optional[Sequence[str]] = None) -> int:
    args = parse_args(argv)

    try:
        resources, warnings = discover_resources()
        categories = build_categories()
        discovered: List[Tuple[Category, List[Asset], "OrderedDict[str, List[Asset]]"]] = []
        for category in categories:
            assets = discover_category(category, warnings)
            check_enum_names(assets, category.enum_class)
            discovered.append((category, assets, group_assets(assets)))

        if not resources:
            print(f"error: no files found in {ASSETS_DIR}", file=sys.stderr)
            return 2

        outputs = [(QRC_PATH, render_qrc(resources))]
        previous: Dict[Path, Optional[List[str]]] = {}
        for category, assets, groups in discovered:
            previous[category.enum_path] = read_previous_enum_names(category.enum_path)
            outputs.append((category.enum_path, render_enum_header(category, groups)))
            outputs.append((category.library_path, build_library_header(category, groups)))
    except GenerationError as error:
        print(f"error: {error}", file=sys.stderr)
        for warning in locals().get("warnings", []):
            print(f"warning: {warning}", file=sys.stderr)
        return 2

    for warning in warnings:
        print(f"warning: {warning}", file=sys.stderr)

    print(f"scanned {ASSETS_DIR.relative_to(PROJECT_ROOT)}: {len(resources)} resource file(s)")
    for category, assets, groups in discovered:
        print(f"  {category.name}: {len(assets)}")
    for category, assets, groups in discovered:
        current = ["NotSet"] + [
            asset.enum_name for items in groups.values() for asset in items
        ]
        report_enum_diff(previous[category.enum_path], current, category.enum_class)

    changed: List[Path] = []
    for path, content in outputs:
        try:
            would_change = not path.is_file() or path.read_bytes() != content.encode("utf-8")
            if not would_change:
                print(f"up to date: {path.relative_to(PROJECT_ROOT)}")
                continue
            if args.check:
                changed.append(path)
                print(f"out of date: {path.relative_to(PROJECT_ROOT)}")
                continue
            if args.dry_run:
                changed.append(path)
                print(f"would write: {path.relative_to(PROJECT_ROOT)}")
                continue
            write_if_changed(path, content)
            changed.append(path)
            print(f"wrote: {path.relative_to(PROJECT_ROOT)}")
        except OSError as error:
            print(f"error: cannot update {path}: {error}", file=sys.stderr)
            return 2

    if args.check and changed:
        print("run `python gen_assets.py` to regenerate them.", file=sys.stderr)
        return 1
    if not changed:
        print("nothing to do")
    return 0


if __name__ == "__main__":
    sys.exit(main())
