#include "LevelMakerWidget.h"

#include <QButtonGroup>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>
#include <QVector>
#include <QVBoxLayout>

namespace {
class TileCanvas : public QWidget {
public:
    explicit TileCanvas(QWidget *parent = nullptr)
        : QWidget(parent),
          tiles(columns * rows, 0),
          tileImages{
              QPixmap(),
              QPixmap(":/Tiles/grass-top-center.png"),
              QPixmap(":/Tiles/dirt-center1.png"),
              QPixmap(":/Tiles/metal.png")
          }
    {
        setFixedSize(columns * tileSize, rows * tileSize);
        setCursor(Qt::CrossCursor);
    }

    void setBrush(int brush) {
        currentBrush = brush;
    }

    void clear() {
        tiles.fill(0);
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.fillRect(rect(), QColor("#D9F0FF"));

        for (int row = 0; row < rows; ++row) {
            for (int column = 0; column < columns; ++column) {
                const QRect cell(column * tileSize, row * tileSize, tileSize, tileSize);
                const int tile = tiles[row * columns + column];

                if (tile > 0) {
                    painter.drawPixmap(cell, tileImages[tile]);
                }

                painter.setPen(QPen(QColor(74, 37, 12, 70), 1));
                painter.drawRect(cell);
            }
        }
    }

    void mousePressEvent(QMouseEvent *event) override {
        if (event->button() == Qt::LeftButton) {
            paintCell(event->position().toPoint());
        }
    }

    void mouseMoveEvent(QMouseEvent *event) override {
        if (event->buttons() & Qt::LeftButton) {
            paintCell(event->position().toPoint());
        }
    }

private:
    static constexpr int columns = 20;
    static constexpr int rows = 10;
    static constexpr int tileSize = 32;

    QVector<int> tiles;
    QPixmap tileImages[4];
    int currentBrush = 1;

    void paintCell(const QPoint &position) {
        const int column = position.x() / tileSize;
        const int row = position.y() / tileSize;
        if (column < 0 || column >= columns || row < 0 || row >= rows) {
            return;
        }

        const int index = row * columns + column;
        if (tiles[index] != currentBrush) {
            tiles[index] = currentBrush;
            update(QRect(column * tileSize, row * tileSize, tileSize, tileSize));
        }
    }
};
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
        QLabel#makerTitle {
            color: #FFFDF7;
            font-family: "Press Start 2P";
            font-size: 24px;
        }
        QPushButton[mapMode="true"] {
            min-width: 100px;
            color: #4A250C;
            background-color: #FFF4B8;
            border: 3px solid #D9A441;
            border-radius: 6px;
            padding: 9px 12px;
            font-family: "Press Start 2P";
            font-size: 9px;
        }
        QPushButton[mapMode="true"]:checked {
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
            padding: 10px 18px;
            font-family: "Press Start 2P";
            font-size: 10px;
        }
    )");

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(18);

    auto *title = new QLabel("LEVEL MAKER", this);
    title->setObjectName("makerTitle");
    title->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(title);

    auto *canvas = new TileCanvas(this);
    auto *brushLayout = new QHBoxLayout;
    brushLayout->setSpacing(10);
    brushLayout->setAlignment(Qt::AlignCenter);

    auto *brushGroup = new QButtonGroup(this);
    brushGroup->setExclusive(true);
    const QStringList brushNames = {"ERASER", "GRASS", "DIRT", "METAL"};
    for (int brush = 0; brush < brushNames.size(); ++brush) {
        auto *button = new QPushButton(brushNames[brush], this);
        button->setProperty("mapMode", true);
        button->setCheckable(true);
        brushGroup->addButton(button, brush);
        brushLayout->addWidget(button);
    }
    brushGroup->button(1)->setChecked(true);
    connect(brushGroup, &QButtonGroup::idClicked, canvas, &TileCanvas::setBrush);
    mainLayout->addLayout(brushLayout);
    mainLayout->addWidget(canvas, 0, Qt::AlignHCenter);

    auto *actionLayout = new QHBoxLayout;
    auto *backButton = new QPushButton("BACK TO CUSTOM LEVELS", this);
    backButton->setObjectName("backButton");
    auto *clearButton = new QPushButton("CLEAR", this);
    clearButton->setProperty("mapMode", true);
    actionLayout->addWidget(backButton);
    actionLayout->addStretch(1);
    actionLayout->addWidget(clearButton);
    mainLayout->addLayout(actionLayout);

    connect(backButton, &QPushButton::clicked, this, &LevelMakerWidget::backToLevels);
    connect(clearButton, &QPushButton::clicked, canvas, &TileCanvas::clear);
}
