#include "LevelMakerWidget.h"

#include "core/level/CustomLevelStorage.h"
#include "ui/dialogs/StyledDialogs.h"

#include <QButtonGroup>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QSignalBlocker>
#include <QSlider>
#include <QSplitter>
#include <QVector>
#include <QVBoxLayout>
#include <QWheelEvent>
#include <QUuid>
#include <QtMath>
#include <functional>
#include <optional>

namespace {
enum class MakerBrush {
    Pencil,
    Brush,
    Line,
    Eraser,
    Pan
};

struct MakerLayer {
    QString name;
    bool visible = true;
    QVector<int> tiles;
};

QIcon makeBrushIcon(MakerBrush brush) {
    QPixmap pixmap(48, 48);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setPen(QPen(QColor("#4A250C"), 3, Qt::SolidLine, Qt::RoundCap));

    switch (brush) {
    case MakerBrush::Pencil:
        painter.setPen(QPen(QColor("#4A250C"), 4, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(12, 36, 33, 15);
        painter.drawLine(33, 15, 38, 20);
        painter.drawLine(38, 20, 17, 41);
        painter.drawLine(10, 38, 17, 45);
        break;
    case MakerBrush::Brush:
        painter.setBrush(QColor("#D96B42"));
        painter.setPen(QPen(QColor("#4A250C"), 2));
        painter.drawEllipse(17, 8, 19, 16);
        painter.drawLine(21, 23, 14, 38);
        painter.drawLine(32, 23, 39, 38);
        painter.setBrush(Qt::NoBrush);
        painter.drawArc(10, 33, 28, 12, 20 * 16, 140 * 16);
        break;
    case MakerBrush::Line:
        painter.setPen(QPen(QColor("#4A250C"), 5, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(9, 38, 39, 9);
        break;
    case MakerBrush::Eraser:
        painter.setBrush(QColor("#FFFDF7"));
        painter.setPen(QPen(QColor("#4A250C"), 3));
        painter.drawPolygon(QPolygon({
            QPoint(11, 31), QPoint(27, 15), QPoint(39, 27),
            QPoint(23, 43), QPoint(11, 31)
        }));
        painter.drawLine(19, 35, 31, 23);
        break;
    case MakerBrush::Pan:
        painter.setBrush(QColor("#FFFDF7"));
        painter.setPen(QPen(QColor("#4A250C"), 2));
        painter.drawEllipse(20, 7, 8, 8);
        painter.drawEllipse(7, 20, 8, 8);
        painter.drawEllipse(33, 20, 8, 8);
        painter.drawEllipse(20, 33, 8, 8);
        painter.setBrush(QColor("#4A250C"));
        painter.drawEllipse(21, 21, 6, 6);
        painter.drawLine(24, 15, 24, 21);
        painter.drawLine(24, 27, 24, 33);
        painter.drawLine(15, 24, 21, 24);
        painter.drawLine(27, 24, 33, 24);
        break;
    }
    return QIcon(pixmap);
}

class TileCanvas : public QWidget {
public:
    explicit TileCanvas(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        resetLayers();
        tileImages = {
            QPixmap(),
            QPixmap(":/Tiles/grass-top-center.png"),
            QPixmap(":/Tiles/dirt-center1.png"),
            QPixmap(":/Tiles/metal.png"),
            QPixmap(":/Tiles/diamond.png"),
            QPixmap(":/Tiles/spikes.png"),
            QPixmap(":/Tiles/mushroom-center.png")
        };
        setScale(1.0);
        setCursor(Qt::CrossCursor);
    }

    void setBrush(MakerBrush brush) {
        currentBrush = brush;
        setCursor(brush == MakerBrush::Pan ? Qt::OpenHandCursor : Qt::CrossCursor);
    }

    void setBrushSize(int size) {
        brushSize = qBound(1, size, 5);
    }

    void setTile(int tile) {
        currentTile = tile;
    }

    void setActiveLayer(int index) {
        if (index >= 0 && index < layers.size()) {
            activeLayer = index;
            update();
        }
    }

    void addLayer() {
        layers.append({QString("Layer %1").arg(layers.size() + 1),
                       true,
                       QVector<int>(columns * rows, 0)});
        activeLayer = layers.size() - 1;
        update();
    }

    void removeActiveLayer() {
        if (layers.size() <= 1) {
            return;
        }
        layers.remove(activeLayer);
        activeLayer = qBound(0, activeLayer, layers.size() - 1);
        update();
    }

    void moveActiveLayer(int offset) {
        const int target = activeLayer + offset;
        if (target < 0 || target >= layers.size()) {
            return;
        }
        layers.swapItemsAt(activeLayer, target);
        activeLayer = target;
        update();
    }

    void setLayerVisible(int index, bool visible) {
        if (index >= 0 && index < layers.size()) {
            layers[index].visible = visible;
            update();
        }
    }

    void clearActiveLayer() {
        if (activeLayer >= 0 && activeLayer < layers.size()) {
            layers[activeLayer].tiles.fill(0);
            update();
        }
    }

    void setScale(qreal scale) {
        scale = qBound(0.5, scale, 3.0);
        const QSize canvasSize(static_cast<int>(columns * tileSize * scale),
                               static_cast<int>(rows * tileSize * scale));
        if (qFuzzyCompare(viewScale, scale) && size() == canvasSize) {
            return;
        }
        viewScale = scale;
        setFixedSize(canvasSize);
        update();
    }

    qreal scale() const {
        return viewScale;
    }

    void setPanHandler(const std::function<void(const QPoint &)> &handler) {
        panHandler = handler;
    }

    int activeLayerIndex() const {
        return activeLayer;
    }

    int layerCount() const {
        return layers.size();
    }

    QString layerName(int index) const {
        return index >= 0 && index < layers.size() ? layers[index].name : QString();
    }

    bool layerVisible(int index) const {
        return index >= 0 && index < layers.size() && layers[index].visible;
    }

    void resetLayers() {
        layers.clear();
        for (int i = 0; i < 7; ++i) {
            layers.append({QString("Layer %1").arg(i + 1),
                           true,
                           QVector<int>(columns * rows, 0)});
        }
        activeLayer = 0;
        update();
    }

    bool setCustomLevelLayers(const QVector<CustomLevelLayer> &customLayers,
                              QString *errorMessage) {
        if (customLayers.isEmpty()) {
            if (errorMessage) {
                *errorMessage = "The custom level has no layers.";
            }
            return false;
        }

        QVector<MakerLayer> loadedLayers;
        loadedLayers.reserve(customLayers.size());
        for (const CustomLevelLayer &layer : customLayers) {
            if (layer.name.isEmpty() || layer.tiles.size() != columns * rows) {
                if (errorMessage) {
                    *errorMessage = "The custom level contains an invalid layer.";
                }
                return false;
            }
            for (int tile : layer.tiles) {
                if (tile < 0 || tile >= tileImages.size()) {
                    if (errorMessage) {
                        *errorMessage = "The custom level contains an invalid tile.";
                    }
                    return false;
                }
            }
            loadedLayers.append({layer.name, layer.visible, layer.tiles});
        }

        layers = loadedLayers;
        activeLayer = 0;
        update();
        return true;
    }

    QVector<CustomLevelLayer> customLevelLayers() const {
        QVector<CustomLevelLayer> customLayers;
        customLayers.reserve(layers.size());
        for (const MakerLayer &layer : layers) {
            customLayers.append({layer.name, layer.visible, layer.tiles});
        }
        return customLayers;
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, false);
        painter.fillRect(rect(), QColor("#9FD1E8"));
        painter.scale(viewScale, viewScale);

        for (int row = 0; row < rows; ++row) {
            for (int column = 0; column < columns; ++column) {
                painter.fillRect(column * tileSize, row * tileSize,
                                 tileSize, tileSize,
                                 (row + column) % 2 ? QColor("#BDE2F2") : QColor("#CBEAF5"));
            }
        }

        for (int layerIndex = 0; layerIndex < layers.size(); ++layerIndex) {
            if (!layers[layerIndex].visible) {
                continue;
            }
            for (int row = 0; row < rows; ++row) {
                for (int column = 0; column < columns; ++column) {
                    const int tile = layers[layerIndex].tiles[row * columns + column];
                    if (tile > 0 && tile < tileImages.size()) {
                        painter.drawPixmap(QRect(column * tileSize, row * tileSize,
                                                 tileSize, tileSize),
                                           tileImages[tile]);
                    }
                }
            }
        }

        painter.setPen(QPen(QColor(74, 37, 12, 55), 1));
        for (int row = 0; row <= rows; ++row) {
            painter.drawLine(0, row * tileSize, columns * tileSize, row * tileSize);
        }
        for (int column = 0; column <= columns; ++column) {
            painter.drawLine(column * tileSize, 0, column * tileSize, rows * tileSize);
        }

        if (lineStart && lineEnd && currentBrush == MakerBrush::Line) {
            painter.setPen(QPen(QColor("#D96B42"), 2, Qt::DashLine));
            painter.drawLine(*lineStart * tileSize + QPoint(tileSize / 2, tileSize / 2),
                             *lineEnd * tileSize + QPoint(tileSize / 2, tileSize / 2));
        }
    }

    void mousePressEvent(QMouseEvent *event) override {
        if (event->button() == Qt::MiddleButton || currentBrush == MakerBrush::Pan) {
            panning = true;
            panStart = event->position().toPoint();
            setCursor(Qt::ClosedHandCursor);
            event->accept();
            return;
        }
        if (event->button() == Qt::LeftButton) {
            const QPoint cell = toCell(event->position().toPoint());
            if (!isInside(cell)) {
                return;
            }
            if (currentBrush == MakerBrush::Line) {
                lineStart = cell;
                lineEnd = cell;
                update();
            } else {
                paintCell(cell);
                dragging = true;
            }
        }
    }

    void mouseMoveEvent(QMouseEvent *event) override {
        if (panning) {
            if (panHandler) {
                panHandler(event->position().toPoint() - panStart);
            }
            panStart = event->position().toPoint();
            event->accept();
            return;
        }
        const QPoint cell = toCell(event->position().toPoint());
        if (currentBrush == MakerBrush::Line && lineStart) {
            lineEnd = cell;
            update();
        } else if (dragging && event->buttons() & Qt::LeftButton) {
            paintCell(cell);
        }
    }

    void mouseReleaseEvent(QMouseEvent *event) override {
        if (panning) {
            panning = false;
            setCursor(currentBrush == MakerBrush::Pan ? Qt::OpenHandCursor : Qt::CrossCursor);
            event->accept();
            return;
        }
        if (event->button() == Qt::LeftButton && currentBrush == MakerBrush::Line && lineStart) {
            const QPoint end = toCell(event->position().toPoint());
            paintLine(*lineStart, end);
            lineStart.reset();
            lineEnd.reset();
            update();
        }
        dragging = false;
    }

    void wheelEvent(QWheelEvent *event) override {
        if (event->modifiers() & Qt::ControlModifier) {
            setScale(viewScale + (event->angleDelta().y() > 0 ? 0.1 : -0.1));
            event->accept();
        } else {
            event->ignore();
        }
    }

private:
    static constexpr int columns = 30;
    static constexpr int rows = 18;
    static constexpr int tileSize = 32;

    QVector<MakerLayer> layers;
    QVector<QPixmap> tileImages;
    int activeLayer = 0;
    int currentTile = 1;
    MakerBrush currentBrush = MakerBrush::Pencil;
    int brushSize = 1;
    qreal viewScale = 1.0;
    bool dragging = false;
    bool panning = false;
    QPoint panStart;
    std::function<void(const QPoint &)> panHandler;
    std::optional<QPoint> lineStart;
    std::optional<QPoint> lineEnd;

    QPoint toCell(const QPoint &position) const {
        const int scaledX = static_cast<int>(position.x() / viewScale);
        const int scaledY = static_cast<int>(position.y() / viewScale);
        return QPoint(scaledX / tileSize, scaledY / tileSize);
    }

    bool isInside(const QPoint &cell) const {
        return cell.x() >= 0 && cell.x() < columns &&
               cell.y() >= 0 && cell.y() < rows;
    }

    void paintCell(const QPoint &cell) {
        if (!isInside(cell) || activeLayer < 0 || activeLayer >= layers.size() ||
            currentBrush == MakerBrush::Line || currentBrush == MakerBrush::Pan) {
            return;
        }

        const int radius = brushSize - 1;
        const int value = currentBrush == MakerBrush::Eraser ? 0 : currentTile;
        for (int dy = -radius; dy <= radius; ++dy) {
            for (int dx = -radius; dx <= radius; ++dx) {
                const QPoint target(cell.x() + dx, cell.y() + dy);
                if (!isInside(target)) {
                    continue;
                }
                const int index = target.y() * columns + target.x();
                layers[activeLayer].tiles[index] = value;
            }
        }
        update();
    }

    void paintLine(const QPoint &start, const QPoint &end) {
        int x0 = start.x();
        int y0 = start.y();
        const int x1 = end.x();
        const int y1 = end.y();
        const int dx = qAbs(x1 - x0);
        const int sx = x0 < x1 ? 1 : -1;
        const int dy = -qAbs(y1 - y0);
        const int sy = y0 < y1 ? 1 : -1;
        int error = dx + dy;

        while (true) {
            paintCell(QPoint(x0, y0));
            if (x0 == x1 && y0 == y1) {
                break;
            }
            const int twiceError = 2 * error;
            if (twiceError >= dy) {
                error += dy;
                x0 += sx;
            }
            if (twiceError <= dx) {
                error += dx;
                y0 += sy;
            }
        }
    }
};

void refreshLayerList(TileCanvas *canvas, QListWidget *layerList)
{
    const QSignalBlocker signalBlocker(layerList);
    layerList->clear();
    for (int i = 0; i < canvas->layerCount(); ++i) {
        auto *item = new QListWidgetItem(canvas->layerName(i));
        item->setCheckState(canvas->layerVisible(i) ? Qt::Checked : Qt::Unchecked);
        layerList->addItem(item);
    }
    layerList->setCurrentRow(canvas->activeLayerIndex());
}
}

LevelMakerWidget::LevelMakerWidget(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet(R"(
        LevelMakerWidget {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                stop:0 #67BFEA, stop:1 #A8DCFA);
        }
        QLabel[panelTitle="true"] {
            color: #FFFDF7;
            font-family: "Press Start 2P";
            font-size: 10px;
        }
        QPushButton[toolButton="true"] {
            min-width: 52px;
            max-width: 52px;
            min-height: 38px;
            color: #4A250C;
            background-color: #FFF4B8;
            border: 3px solid #D9A441;
            border-radius: 6px;
            font-family: "Press Start 2P";
            font-size: 7px;
        }
        QPushButton[toolButton="true"]:checked {
            color: #FFFDF7;
            background-color: #D96B42;
            border-color: #8E3E25;
        }
        QPushButton#backButton {
            color: #FFFDF7;
            background-color: #D96B42;
            border: 3px solid #8E3E25;
            border-bottom-width: 6px;
            border-radius: 6px;
            padding: 10px 14px;
            font-family: "Press Start 2P";
            font-size: 8px;
        }
        QPushButton#saveButton {
            color: #FFFDF7;
            background-color: #55A85A;
            border: 3px solid #347A38;
            border-bottom-width: 6px;
            border-radius: 6px;
            padding: 10px 14px;
            font-family: "Press Start 2P";
            font-size: 8px;
        }
        QPushButton#deleteLevelButton {
            color: #FFFDF7;
            background-color: #D96B42;
            border: 3px solid #8E3E25;
            border-bottom-width: 6px;
            border-radius: 6px;
            padding: 10px 14px;
            font-family: "Press Start 2P";
            font-size: 8px;
        }
        QPushButton#deleteLevelButton:disabled {
            color: #806F56;
            background-color: #D8CCAA;
            border-color: #A99A79;
        }
        QPushButton#backButton:hover {
            background-color: #E68153;
        }
        QPushButton#backButton:pressed {
            border-top-width: 6px;
            border-bottom-width: 3px;
            padding-top: 13px;
        }
        QPushButton#addLayerButton, QPushButton#removeLayerButton,
        QPushButton#moveUpButton, QPushButton#moveDownButton {
            min-height: 38px;
            padding: 7px 8px;
            color: #4A250C;
            background-color: #FFF4B8;
            border: 3px solid #D9A441;
            border-bottom-width: 6px;
            border-radius: 6px;
            font-family: "Press Start 2P";
            font-size: 7px;
        }
        QPushButton#addLayerButton:hover, QPushButton#removeLayerButton:hover,
        QPushButton#moveUpButton:hover, QPushButton#moveDownButton:hover {
            background-color: #FFE58A;
            border-color: #C58B2B;
        }
        QPushButton#addLayerButton:pressed, QPushButton#removeLayerButton:pressed,
        QPushButton#moveUpButton:pressed, QPushButton#moveDownButton:pressed {
            border-top-width: 6px;
            border-bottom-width: 3px;
            padding-top: 10px;
        }
        QPushButton#addLayerButton {
            color: #FFFDF7;
            background-color: #55A85A;
            border-color: #347A38;
        }
        QPushButton#addLayerButton:hover {
            background-color: #69BD6E;
        }
        QPushButton#removeLayerButton, QPushButton#clearLayerButton {
            color: #FFFDF7;
            background-color: #D96B42;
            border-color: #8E3E25;
        }
        QPushButton#removeLayerButton:hover, QPushButton#clearLayerButton:hover {
            background-color: #E68153;
        }
        QPushButton#clearLayerButton {
            min-height: 40px;
            padding: 8px 10px;
            border: 3px solid #8E3E25;
            border-bottom-width: 6px;
            border-radius: 6px;
            font-family: "Press Start 2P";
            font-size: 8px;
        }
        QPushButton#clearLayerButton:pressed {
            border-top-width: 6px;
            border-bottom-width: 3px;
            padding-top: 11px;
        }
        QFrame#leftPanel, QFrame#rightPanel {
            background-color: rgba(255, 244, 184, 210);
            border: 3px solid #D9A441;
            border-radius: 8px;
        }
        QListWidget {
            background: #FFFDF7;
            border: 2px solid #B18A50;
            outline: none;
            font-family: "Press Start 2P";
            font-size: 8px;
        }
        QListWidget::item {
            min-height: 42px;
            padding: 5px;
            color: #4A250C;
            border-bottom: 1px solid #E0C98A;
        }
        QListWidget::item:selected {
            background: #FFE58A;
            border: 2px solid #D96B42;
        }
        QListWidget::indicator {
            width: 18px;
            height: 18px;
            border: 2px solid #B18A50;
            border-radius: 4px;
            background: transparent;
        }
        QListWidget::indicator:checked {
            background: #55B85A;
            border-color: #31823A;
            image: none;
        }
    )");

    auto *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(12, 10, 12, 10);
    rootLayout->setSpacing(8);

    auto *topLayout = new QGridLayout;
    topLayout->setContentsMargins(0, 0, 0, 0);
    topLayout->setColumnStretch(0, 1);
    topLayout->setColumnStretch(1, 1);
    topLayout->setColumnStretch(2, 1);
    auto *backButton = new QPushButton("BACK TO CUSTOM LEVELS", this);
    backButton->setObjectName("backButton");
    topLayout->addWidget(backButton, 0, 0, Qt::AlignLeft);
    auto *title = new QLabel("LEVEL MAKER", this);
    title->setObjectName("makerTitle");
    title->setProperty("panelTitle", true);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("color: white; font-family: 'Press Start 2P'; font-size: 16px;");
    topLayout->addWidget(title, 0, 1);
    auto *actionLayout = new QHBoxLayout;
    auto *deleteButton = new QPushButton("DELETE LEVEL", this);
    deleteButton->setObjectName("deleteLevelButton");
    deleteButton->setEnabled(false);
    deleteLevelButton = deleteButton;
    auto *saveButton = new QPushButton("SAVE LEVEL", this);
    saveButton->setObjectName("saveButton");
    actionLayout->addWidget(deleteButton);
    actionLayout->addWidget(saveButton);
    topLayout->addLayout(actionLayout, 0, 2, Qt::AlignRight);
    rootLayout->addLayout(topLayout);

    auto *workspace = new QSplitter(Qt::Horizontal, this);
    workspace->setHandleWidth(8);
    workspace->setChildrenCollapsible(false);

    auto *leftPanel = new QFrame(this);
    leftPanel->setObjectName("leftPanel");
    leftPanel->setMinimumWidth(210);
    leftPanel->setMaximumWidth(280);
    auto *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(10, 10, 10, 10);
    leftLayout->setSpacing(8);

    auto *brushTitle = new QLabel("BRUSH", leftPanel);
    brushTitle->setProperty("panelTitle", true);
    leftLayout->addWidget(brushTitle);

    auto *brushLayout = new QGridLayout;
    brushLayout->setSpacing(6);
    auto *brushGroup = new QButtonGroup(leftPanel);
    brushGroup->setExclusive(true);
    const QStringList brushNames = {"Pencil", "Brush", "Line", "Eraser", "Pan"};
    const MakerBrush brushTypes[] = {
        MakerBrush::Pencil,
        MakerBrush::Brush,
        MakerBrush::Line,
        MakerBrush::Eraser,
        MakerBrush::Pan
    };
    for (int brush = 0; brush < brushNames.size(); ++brush) {
        auto *button = new QPushButton(leftPanel);
        button->setProperty("toolButton", true);
        button->setFixedSize(48, 48);
        button->setIcon(makeBrushIcon(brushTypes[brush]));
        button->setIconSize(QSize(38, 38));
        button->setToolTip(brushNames[brush]);
        button->setCheckable(true);
        brushGroup->addButton(button, brush);
        brushLayout->addWidget(button, brush / 3, brush % 3);
    }
    brushGroup->button(static_cast<int>(MakerBrush::Pencil))->setChecked(true);
    leftLayout->addLayout(brushLayout);

    auto *sizeTitle = new QLabel("SIZE  1", leftPanel);
    sizeTitle->setProperty("panelTitle", true);
    leftLayout->addWidget(sizeTitle);

    auto *brushSizeSlider = new QSlider(Qt::Horizontal, leftPanel);
    brushSizeSlider->setRange(1, 5);
    brushSizeSlider->setValue(1);
    brushSizeSlider->setPageStep(1);
    brushSizeSlider->setStyleSheet(
        "QSlider::groove:horizontal { height: 8px; background:#FFFDF7; border:2px solid #D9A441; border-radius:4px; }"
        "QSlider::handle:horizontal { width:18px; margin:-6px 0; background:#D96B42; border:2px solid #8E3E25; border-radius:8px; }");
    leftLayout->addWidget(brushSizeSlider);

    auto *blocksTitle = new QLabel("BLOCKS", leftPanel);
    blocksTitle->setProperty("panelTitle", true);
    leftLayout->addWidget(blocksTitle);

    auto *blockGrid = new QGridLayout;
    blockGrid->setSpacing(5);
    auto *tileGroup = new QButtonGroup(leftPanel);
    tileGroup->setExclusive(true);
    const QStringList tileNames = {"GRASS", "DIRT", "METAL", "GEM", "SPIKES", "MUSH"};
    const QStringList tileResources = {
        ":/Tiles/grass-top-center.png",
        ":/Tiles/dirt-center1.png",
        ":/Tiles/metal.png",
        ":/Tiles/diamond.png",
        ":/Tiles/spikes.png",
        ":/Tiles/mushroom-center.png"
    };
    for (int tile = 0; tile < tileNames.size(); ++tile) {
        auto *button = new QPushButton(leftPanel);
        button->setCheckable(true);
        button->setFixedSize(58, 58);
        button->setToolTip(tileNames[tile]);
        button->setIcon(QIcon(tileResources[tile]));
        button->setIconSize(QSize(48, 48));
        button->setStyleSheet("QPushButton { background:#FFFDF7; border:3px solid #D9A441; border-radius:6px; }"
                              "QPushButton:checked { background:#FFE58A; border:3px solid #D96B42; }");
        tileGroup->addButton(button, tile + 1);
        blockGrid->addWidget(button, tile / 3, tile % 3);
    }
    tileGroup->button(1)->setChecked(true);
    leftLayout->addLayout(blockGrid);
    leftLayout->addStretch();

    auto *clearActiveButton = new QPushButton("CLEAR LAYER", leftPanel);
    clearActiveButton->setObjectName("clearLayerButton");
    clearActiveButton->setMinimumWidth(130);
    leftLayout->addWidget(clearActiveButton);

    auto *canvas = new TileCanvas(this);
    canvas->setObjectName("levelCanvas");
    canvasWidget = canvas;
    connect(brushSizeSlider, &QSlider::valueChanged, canvas, [canvas, sizeTitle](int size) {
        canvas->setBrushSize(size);
        sizeTitle->setText(QString("SIZE  %1").arg(size));
    });
    auto *center = new QWidget(this);
    auto *centerLayout = new QVBoxLayout(center);
    centerLayout->setContentsMargins(0, 0, 0, 0);
    centerLayout->setSpacing(6);

    auto *zoomLayout = new QHBoxLayout;
    auto *zoomOut = new QPushButton("-", center);
    auto *zoomLabel = new QLabel("100%", center);
    zoomLabel->setAlignment(Qt::AlignCenter);
    zoomLabel->setMinimumWidth(70);
    auto *zoomIn = new QPushButton("+", center);
    auto *fitButton = new QPushButton("FIT", center);
    for (auto *button : {zoomOut, zoomIn, fitButton}) {
        button->setFixedHeight(32);
        button->setStyleSheet("QPushButton { background:#FFF4B8; border:2px solid #D9A441; border-radius:5px; "
                              "font-family:'Press Start 2P'; font-size:8px; }");
    }
    zoomOut->setFixedWidth(32);
    zoomIn->setFixedWidth(32);
    fitButton->setFixedWidth(52);
    zoomLayout->addStretch();
    zoomLayout->addWidget(zoomOut);
    zoomLayout->addWidget(zoomLabel);
    zoomLayout->addWidget(zoomIn);
    zoomLayout->addWidget(fitButton);
    zoomLayout->addStretch();
    centerLayout->addLayout(zoomLayout);

    auto *scrollArea = new QScrollArea(center);
    scrollArea->setWidgetResizable(false);
    scrollArea->setAlignment(Qt::AlignCenter);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setStyleSheet("background: #86BDD4;");
    scrollArea->setWidget(canvas);
    centerLayout->addWidget(scrollArea, 1);

    auto *rightPanel = new QFrame(this);
    rightPanel->setObjectName("rightPanel");
    rightPanel->setMinimumWidth(210);
    rightPanel->setMaximumWidth(280);
    auto *rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->setContentsMargins(10, 10, 10, 10);
    rightLayout->setSpacing(8);

    auto *layersTitle = new QLabel("LAYERS", rightPanel);
    layersTitle->setProperty("panelTitle", true);
    rightLayout->addWidget(layersTitle);

    auto *layerList = new QListWidget(rightPanel);
    layerListWidget = layerList;
    rightLayout->addWidget(layerList, 1);
    refreshLayerList(canvas, layerList);

    auto *layerButtons = new QGridLayout;
    auto *addLayer = new QPushButton("ADD", rightPanel);
    auto *removeLayer = new QPushButton("REMOVE", rightPanel);
    auto *moveUp = new QPushButton("UP", rightPanel);
    auto *moveDown = new QPushButton("DOWN", rightPanel);
    addLayer->setObjectName("addLayerButton");
    removeLayer->setObjectName("removeLayerButton");
    moveUp->setObjectName("moveUpButton");
    moveDown->setObjectName("moveDownButton");
    for (auto *button : {addLayer, removeLayer, moveUp, moveDown}) {
        button->setMinimumWidth(74);
    }
    layerButtons->addWidget(addLayer, 0, 0);
    layerButtons->addWidget(removeLayer, 0, 1);
    layerButtons->addWidget(moveUp, 1, 0);
    layerButtons->addWidget(moveDown, 1, 1);
    rightLayout->addLayout(layerButtons);

    workspace->addWidget(leftPanel);
    workspace->addWidget(center);
    workspace->addWidget(rightPanel);
    workspace->setStretchFactor(0, 20);
    workspace->setStretchFactor(1, 60);
    workspace->setStretchFactor(2, 20);
    rootLayout->addWidget(workspace, 1);

    connect(brushGroup, &QButtonGroup::idClicked, canvas, [canvas](int id) {
        canvas->setBrush(static_cast<MakerBrush>(id));
    });
    connect(tileGroup, &QButtonGroup::idClicked, canvas, &TileCanvas::setTile);
    connect(backButton, &QPushButton::clicked, this, &LevelMakerWidget::backToLevels);
    connect(saveButton, &QPushButton::clicked, this, [this, canvas]() {
        bool accepted = false;
        const QString name = StyledDialogs::askLevelName(
            this, currentLevelName, accepted).trimmed();
        if (!accepted) {
            return;
        }
        if (name.isEmpty()) {
            StyledDialogs::showMessage(
                this, QMessageBox::Warning, "Save Custom Level",
                "Enter a name for the level.");
            return;
        }

        CustomLevel level;
        level.id = currentLevelId.isEmpty()
            ? QUuid::createUuid().toString(QUuid::WithoutBraces)
            : currentLevelId;
        level.name = name;
        level.layers = canvas->customLevelLayers();

        QString errorMessage;
        if (!CustomLevelStorage::save(level, &errorMessage)) {
            StyledDialogs::showMessage(
                this, QMessageBox::Warning, "Save Custom Level", errorMessage);
            return;
        }
        currentLevelId = level.id;
        currentLevelName = name;
        deleteLevelButton->setEnabled(true);
        emit customLevelsChanged();
        StyledDialogs::showMessage(
            this, QMessageBox::Information, "Save Custom Level",
            QString("Level saved locally:\n%1").arg(CustomLevelStorage::filePath()));
    });
    connect(deleteButton, &QPushButton::clicked, this, [this]() {
        if (currentLevelId.isEmpty()) {
            return;
        }

        const QMessageBox::StandardButton answer =
            StyledDialogs::confirmDelete(this, currentLevelName);
        if (answer != QMessageBox::Yes) {
            return;
        }

        QString errorMessage;
        if (!CustomLevelStorage::remove(currentLevelId, &errorMessage)) {
            StyledDialogs::showMessage(
                this, QMessageBox::Warning, "Delete Custom Level", errorMessage);
            return;
        }

        startNewLevel();
        emit customLevelsChanged();
        emit backToLevels();
    });
    connect(clearActiveButton, &QPushButton::clicked, canvas, &TileCanvas::clearActiveLayer);

    connect(layerList, &QListWidget::currentRowChanged, canvas, &TileCanvas::setActiveLayer);
    connect(layerList, &QListWidget::itemChanged, canvas, [canvas](QListWidgetItem *item) {
        const int index = item->listWidget()->row(item);
        canvas->setLayerVisible(index, item->checkState() == Qt::Checked);
    });
    connect(addLayer, &QPushButton::clicked, canvas, [canvas, layerList]() {
        canvas->addLayer();
        refreshLayerList(canvas, layerList);
    });
    connect(removeLayer, &QPushButton::clicked, canvas, [canvas, layerList]() {
        canvas->removeActiveLayer();
        refreshLayerList(canvas, layerList);
    });
    connect(moveUp, &QPushButton::clicked, canvas, [canvas, layerList]() {
        canvas->moveActiveLayer(-1);
        refreshLayerList(canvas, layerList);
    });
    connect(moveDown, &QPushButton::clicked, canvas, [canvas, layerList]() {
        canvas->moveActiveLayer(1);
        refreshLayerList(canvas, layerList);
    });

    connect(zoomIn, &QPushButton::clicked, canvas, [canvas, zoomLabel]() {
        canvas->setScale(canvas->scale() + 0.1);
        zoomLabel->setText(QString("%1%").arg(qRound(canvas->scale() * 100)));
    });
    connect(zoomOut, &QPushButton::clicked, canvas, [canvas, zoomLabel]() {
        canvas->setScale(canvas->scale() - 0.1);
        zoomLabel->setText(QString("%1%").arg(qRound(canvas->scale() * 100)));
    });
    connect(fitButton, &QPushButton::clicked, canvas, [canvas, scrollArea, zoomLabel]() {
        const qreal scaleX = scrollArea->viewport()->width() /
                             (30.0 * 32.0);
        const qreal scaleY = scrollArea->viewport()->height() /
                             (18.0 * 32.0);
        const qreal scale = qBound(0.5, qMin(scaleX, scaleY), 3.0);
        canvas->setScale(scale);
        zoomLabel->setText(QString("%1%").arg(qRound(scale * 100)));
    });
    canvas->setPanHandler([scrollArea](const QPoint &delta) {
        scrollArea->horizontalScrollBar()->setValue(
            scrollArea->horizontalScrollBar()->value() - delta.x());
        scrollArea->verticalScrollBar()->setValue(
            scrollArea->verticalScrollBar()->value() - delta.y());
    });
}

void LevelMakerWidget::startNewLevel()
{
    if (!canvasWidget || !layerListWidget) {
        return;
    }

    auto *canvas = static_cast<TileCanvas *>(canvasWidget);
    canvas->resetLayers();
    currentLevelId.clear();
    currentLevelName.clear();
    findChild<QLabel *>("makerTitle")->setText("LEVEL MAKER");
    refreshLayerList(canvas, layerListWidget);
    deleteLevelButton->setEnabled(false);
}

bool LevelMakerWidget::editLevel(const CustomLevel &level, QString *errorMessage)
{
    if (!canvasWidget || !layerListWidget || level.id.isEmpty() || level.name.isEmpty()) {
        if (errorMessage) {
            *errorMessage = "The selected custom level is invalid.";
        }
        return false;
    }

    auto *canvas = static_cast<TileCanvas *>(canvasWidget);
    if (!canvas->setCustomLevelLayers(level.layers, errorMessage)) {
        return false;
    }

    currentLevelId = level.id;
    currentLevelName = level.name;
    findChild<QLabel *>("makerTitle")->setText("EDIT CUSTOM LEVEL");
    findChild<QLabel *>("makerTitle")->setToolTip(level.name);
    refreshLayerList(canvas, layerListWidget);
    deleteLevelButton->setEnabled(true);
    return true;
}
