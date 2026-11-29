#include "LevelSelectWidget.h"

#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QPainter>
#include <QPainterPath>
#include <QResizeEvent>
#include <QList>
#include <functional>

namespace {
class LevelNodeButton : public QPushButton {
public:
    explicit LevelNodeButton(const QString &text, QWidget *parent)
        : QPushButton(text, parent)
    {
        setStyleSheet(QString());
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        const QPointF points[] = {
            QPointF(width() / 2.0, 2.0),
            QPointF(width() - 2.0, height() / 2.0),
            QPointF(width() / 2.0, height() - 2.0),
            QPointF(2.0, height() / 2.0)
        };

        painter.setPen(QPen(QColor("#D9A441"), 5));
        painter.setBrush(QColor("#FFF4B8"));
        painter.drawPolygon(points, 4);

        painter.setPen(QColor("#4A250C"));
        painter.setFont(QFont("Press Start 2P", 14));
        painter.drawText(rect(), Qt::AlignCenter, text());
    }
};

class LevelTreePage : public QWidget {
public:
    LevelTreePage(QWidget *parent, const std::function<void(int, bool)> &selectLevel)
        : QWidget(parent)
    {
        setMinimumHeight(440);

        for (int level = 1; level <= 15; ++level) {
            auto *button = new LevelNodeButton(QString::number(level), this);
            button->setProperty("levelNode", true);
            button->setFixedSize(48, 48);
            button->setAccessibleName(QString("Normal Map %1").arg(level));
            connect(button, &QPushButton::clicked, this, [selectLevel, level] {
                selectLevel(level, false);
            });
            nodes.append(button);
        }
    }

protected:
    void resizeEvent(QResizeEvent *event) override {
        QWidget::resizeEvent(event);

        positions.clear();

        const int centerX = width() / 2;
        const int spacing = qMax(58, width() / 7);

        positions.append(QPoint(centerX, 380));
        positions.append(QPoint(centerX, 320));
        positions.append(QPoint(centerX, 260));
        positions.append(QPoint(centerX, 200));
        positions.append(QPoint(centerX, 140));
        positions.append(QPoint(centerX, 80));

        positions.append(QPoint(centerX - spacing, 200));
        positions.append(QPoint(centerX - spacing * 2, 200));
        positions.append(QPoint(centerX - spacing * 3, 200));

        positions.append(QPoint(centerX + spacing, 200));
        positions.append(QPoint(centerX + spacing * 2, 200));
        positions.append(QPoint(centerX + spacing * 3, 200));

        positions.append(QPoint(centerX - spacing, 140));
        positions.append(QPoint(centerX + spacing, 140));
        positions.append(QPoint(centerX, 30));

        for (int i = 0; i < nodes.size(); ++i) {
            nodes[i]->move(positions[i].x() - nodes[i]->width() / 2,
                           positions[i].y() - nodes[i]->height() / 2);
        }
    }

    void paintEvent(QPaintEvent *event) override {
        QWidget::paintEvent(event);
        if (positions.size() != nodes.size()) {
            return;
        }

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(QColor("#7A5A35"), 5, Qt::SolidLine, Qt::RoundCap));

        auto drawWavyConnection = [&painter](const QPoint &start, const QPoint &end, int direction) {
            QPainterPath path(start);
            const qreal dx = end.x() - start.x();
            const qreal dy = end.y() - start.y();
            const qreal bend = qMin(12.0, qMax(7.0, qSqrt(dx * dx + dy * dy) * 0.12)) * direction;

            path.cubicTo(start.x() + dx * 0.28 + bend,
                         start.y() + dy * 0.28,
                         start.x() + dx * 0.72 - bend,
                         start.y() + dy * 0.72,
                         end.x(), end.y());
            painter.drawPath(path);
        };

        int direction = 1;
        const int connections[][2] = {
            {0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5},
            {3, 6}, {6, 7}, {7, 8},
            {3, 9}, {9, 10}, {10, 11},
            {4, 12}, {4, 13}, {5, 14}
        };

        for (const auto &connection : connections) {
            drawWavyConnection(positions[connection[0]], positions[connection[1]], direction);
            direction = -direction;
        }
    }

private:
    QList<QPushButton *> nodes;
    QList<QPoint> positions;
};
}

LevelSelectWidget::LevelSelectWidget(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet(R"(
        LevelSelectWidget {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                stop:0 #67BFEA, stop:1 #A8DCFA);
        }
        QLabel#levelTitle {
            color: #FFFDF7;
            font-family: "Press Start 2P";
            font-size: 32px;
        }
        QPushButton[levelTile="true"] {
            min-width: 112px;
            max-width: 112px;
            min-height: 112px;
            max-height: 112px;
            color: #4A250C;
            background-color: #FFF4B8;
            border: 4px solid #D9A441;
            border-bottom-width: 8px;
            border-radius: 8px;
            font-family: "Press Start 2P";
            font-size: 20px;
        }
        QPushButton[levelTile="true"]:hover {
            background-color: #FFE58A;
            border-color: #E4B44F;
        }
        QPushButton[levelTile="true"]:pressed {
            border-top-width: 8px;
            border-bottom-width: 4px;
        }
        QPushButton[mapMode="true"] {
            min-width: 150px;
            color: #4A250C;
            background-color: #FFF4B8;
            border: 3px solid #D9A441;
            border-radius: 6px;
            padding: 10px 14px;
            font-family: "Press Start 2P";
            font-size: 10px;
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
    mainLayout->setContentsMargins(40, 36, 40, 36);
    mainLayout->setSpacing(24);

    auto *title = new QLabel("CHOOSE LEVEL", this);
    title->setObjectName("levelTitle");
    title->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(title);

    auto *modeLayout = new QHBoxLayout;
    modeLayout->setSpacing(12);
    modeLayout->setAlignment(Qt::AlignCenter);

    auto *normalButton = new QPushButton("NORMAL MAPS", this);
    normalButton->setProperty("mapMode", true);
    normalButton->setCheckable(true);
    normalButton->setChecked(true);

    auto *customButton = new QPushButton("CUSTOM MAPS", this);
    customButton->setProperty("mapMode", true);
    customButton->setCheckable(true);

    modeLayout->addWidget(normalButton);
    modeLayout->addWidget(customButton);
    mainLayout->addLayout(modeLayout);

    auto *levelPages = new QStackedWidget(this);

    auto createLevelPage = [this, levelPages](int levelCount, bool isCustomMap) {
        auto *page = new QWidget(levelPages);
        auto *grid = new QGridLayout(page);
        grid->setSpacing(18);
        grid->setAlignment(Qt::AlignCenter);

        for (int level = 1; level <= levelCount; ++level) {
            auto *button = new QPushButton(QString::number(level), page);
            button->setProperty("levelTile", true);
            button->setAccessibleName(isCustomMap
                ? QString("Custom Map %1").arg(level)
                : QString("Normal Map %1").arg(level));
            connect(button, &QPushButton::clicked, this, [this, level, isCustomMap] {
                emit levelSelected(level, isCustomMap);
            });
            grid->addWidget(button, (level - 1) / 3, (level - 1) % 3);
        }

        levelPages->addWidget(page);
    };

    auto *normalTree = new LevelTreePage(levelPages, [this](int level, bool isCustomMap) {
        emit levelSelected(level, isCustomMap);
    });
    levelPages->addWidget(normalTree);
    createLevelPage(3, true);

    connect(normalButton, &QPushButton::clicked, this, [levelPages, normalButton, customButton] {
        normalButton->setChecked(true);
        customButton->setChecked(false);
        levelPages->setCurrentIndex(0);
    });
    connect(customButton, &QPushButton::clicked, this, [levelPages, normalButton, customButton] {
        customButton->setChecked(true);
        normalButton->setChecked(false);
        levelPages->setCurrentIndex(1);
    });

    mainLayout->addWidget(levelPages, 1);

    backButton = new QPushButton("BACK", this);
    backButton->setObjectName("backButton");
    connect(backButton, &QPushButton::clicked, this, &LevelSelectWidget::backToMenu);
    mainLayout->addWidget(backButton, 0, Qt::AlignLeft);
}
