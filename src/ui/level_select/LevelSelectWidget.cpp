#include "LevelSelectWidget.h"

#include "core/level/CustomLevelStorage.h"
#include "ui/dialogs/StyledDialogs.h"

#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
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
    explicit LevelNodeButton(QWidget *parent)
        : QPushButton(parent)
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
    }
};

class NewLevelButton : public QPushButton {
public:
    explicit NewLevelButton(QWidget *parent)
        : QPushButton(parent)
    {
        setProperty("levelTile", true);
        setFixedSize(112, 112);
        setAccessibleName("Create new custom level");
        setCursor(Qt::PointingHandCursor);
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        painter.setBrush(isDown() ? QColor("#FFE58A") : QColor("#FFF4B8"));
        painter.setPen(QPen(QColor("#D9A441"), 4));
        painter.drawRoundedRect(rect().adjusted(3, 3, -3, -3), 8, 8);
        painter.setPen(QPen(isDown() ? QColor("#8E3E25") : QColor("#D9A441"), 7));
        painter.drawLine(13, height() - 5, width() - 13, height() - 5);

        constexpr int cellSize = 10;
        const int gridWidth = cellSize * 5;
        const int gridHeight = cellSize * 3;
        const int gridLeft = (width() - gridWidth) / 2;
        const int gridTop = 15;

        painter.setPen(QPen(QColor("#B18A50"), 1));
        painter.setBrush(QColor("#EAF7D8"));
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 5; ++column) {
                painter.drawRect(gridLeft + column * cellSize,
                                 gridTop + row * cellSize,
                                 cellSize,
                                 cellSize);
            }
        }

        painter.setPen(QColor("#4A250C"));
        painter.setFont(QFont("Press Start 2P", 8));
        painter.drawText(QRect(8, gridTop + gridHeight + 10, width() - 16, 24),
                         Qt::AlignCenter,
                         "ADD LEVEL");
    }
};

class LevelTreePage : public QWidget {
public:
    LevelTreePage(QWidget *parent, const std::function<void(int, bool)> &selectLevel)
        : QWidget(parent)
    {
        setMinimumHeight(440);

        for (int level = 1; level <= 15; ++level) {
            auto *button = new LevelNodeButton(this);
            button->setProperty("levelNode", true);
            button->setFixedSize(60, 60);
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
        const int horizontalSpacing = qMin(100, qMax(55, (centerX - 35) / 3));
        const int verticalSpacing = (height() - 80) / 6;
        const int bottomY = height() - 40;
        const int branchY = bottomY - 3 * verticalSpacing;

        positions.append(QPoint(centerX, bottomY));
        positions.append(QPoint(centerX, bottomY - verticalSpacing));
        positions.append(QPoint(centerX, bottomY - 2 * verticalSpacing));
        positions.append(QPoint(centerX, branchY));
        positions.append(QPoint(centerX, bottomY - 4 * verticalSpacing));
        positions.append(QPoint(centerX, bottomY - 5 * verticalSpacing));

        positions.append(QPoint(centerX - horizontalSpacing, branchY));
        positions.append(QPoint(centerX - horizontalSpacing * 2, branchY));
        positions.append(QPoint(centerX - horizontalSpacing * 3, branchY));

        positions.append(QPoint(centerX + horizontalSpacing, branchY));
        positions.append(QPoint(centerX + horizontalSpacing * 2, branchY));
        positions.append(QPoint(centerX + horizontalSpacing * 3, branchY));

        const int upperBranchY = bottomY - 4 * verticalSpacing;
        positions.append(QPoint(centerX - horizontalSpacing, upperBranchY));
        positions.append(QPoint(centerX + horizontalSpacing, upperBranchY));
        positions.append(QPoint(centerX, bottomY - 6 * verticalSpacing));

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

        const int connections[][2] = {
            {0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5},
            {3, 6}, {6, 7}, {7, 8},
            {3, 9}, {9, 10}, {10, 11},
            {4, 12}, {4, 13}, {5, 14}
        };

        for (const auto &connection : connections) {
            painter.drawLine(positions[connection[0]], positions[connection[1]]);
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
        QPushButton[customLevelTile="true"] {
            min-width: 112px;
            max-width: 112px;
            min-height: 112px;
            max-height: 112px;
            color: #4A250C;
            background-color: #FFF4B8;
            border: 4px solid #D9A441;
            border-bottom-width: 8px;
            border-radius: 8px;
            padding: 4px;
            font-family: "Press Start 2P";
            font-size: 8px;
        }
        QPushButton[customLevelTile="true"]:hover {
            background-color: #FFE58A;
            border-color: #E4B44F;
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
        if (isCustomMap) {
            customLevelsGrid = grid;
        }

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
    createLevelPage(0, true);
    refreshCustomLevels();

    connect(normalButton, &QPushButton::clicked, this, [levelPages, normalButton, customButton] {
        normalButton->setChecked(true);
        customButton->setChecked(false);
        levelPages->setCurrentIndex(0);
    });
    connect(customButton, &QPushButton::clicked, this, [this, levelPages, normalButton, customButton] {
        customButton->setChecked(true);
        normalButton->setChecked(false);
        refreshCustomLevels();
        levelPages->setCurrentIndex(1);
    });

    mainLayout->addWidget(levelPages, 1);

    backButton = new QPushButton("BACK", this);
    backButton->setObjectName("backButton");
    connect(backButton, &QPushButton::clicked, this, &LevelSelectWidget::backToMenu);
    mainLayout->addWidget(backButton, 0, Qt::AlignLeft);
}

void LevelSelectWidget::refreshCustomLevels()
{
    if (!customLevelsGrid) {
        return;
    }

    while (QLayoutItem *item = customLevelsGrid->takeAt(0)) {
        delete item->widget();
        delete item;
    }

    QVector<CustomLevel> levels;
    QString errorMessage;
    if (!CustomLevelStorage::loadAll(levels, &errorMessage)) {
        StyledDialogs::showMessage(
            this, QMessageBox::Warning, "Custom Levels", errorMessage);
    }

    for (int i = 0; i < levels.size(); ++i) {
        auto *levelButton = new QPushButton(this);
        levelButton->setProperty("customLevelTile", true);
        levelButton->setFixedSize(112, 112);
        levelButton->setToolTip(levels[i].name);
        levelButton->setAccessibleName(QString("Edit custom level: %1").arg(levels[i].name));

        const QString truncatedName = levels[i].name.left(30);
        QString displayName;
        for (int character = 0; character < truncatedName.size(); character += 10) {
            if (!displayName.isEmpty()) {
                displayName += '\n';
            }
            displayName += truncatedName.mid(character, 10);
        }
        if (levels[i].name.size() > truncatedName.size()) {
            displayName += "\n...";
        }
        levelButton->setText(displayName);
        connect(levelButton, &QPushButton::clicked, this, [this, level = levels[i]] {
            emit editCustomLevelRequested(level);
        });
        customLevelsGrid->addWidget(levelButton, i / 3, i % 3);
    }

    auto *newLevelButton = new NewLevelButton(this);
    connect(newLevelButton, &QPushButton::clicked,
            this, &LevelSelectWidget::createLevelRequested);
    customLevelsGrid->addWidget(newLevelButton, levels.size() / 3, levels.size() % 3);
}
