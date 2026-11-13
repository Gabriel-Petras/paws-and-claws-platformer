#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"

QRC="Res/assets.qrc"
BASE="Resources"
REL="../Resources"          # path from the .qrc's folder to Resources
DIRS=(Tiles Characters Backgrounds)

xml_escape() {
  local s=$1
  s=${s//&/&amp;}; s=${s//</&lt;}; s=${s//>/&gt;}; s=${s//\"/&quot;}
  printf '%s' "$s"
}

TMP="$(mktemp)"
{
  echo '<RCC>'
  echo '  <qresource prefix="/">'
  for d in "${DIRS[@]}"; do
    if [[ ! -d "$BASE/$d" ]]; then
      echo "Warning: $BASE/$d not found, skipping" >&2
      continue
    fi
    while IFS= read -r -d '' f; do
      rel=${f#"$BASE/"}     # e.g. Tiles/grass.png
      printf '    <file alias="%s">%s/%s</file>\n' \
        "$(xml_escape "$rel")" "$REL" "$(xml_escape "$rel")"
    done < <(find "$BASE/$d" -type f ! -name '.*' -print0 | sort -z)
  done
  echo '  </qresource>'
  echo '</RCC>'
} > "$TMP"

mv "$TMP" "$QRC"
echo "Wrote $QRC with $(grep -c '<file ' "$QRC") entries"