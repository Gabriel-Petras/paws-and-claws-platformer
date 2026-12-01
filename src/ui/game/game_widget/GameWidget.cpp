#include "ui/game/game_widget/GameWidget.h"

#include <QStackedLayout>
#include <QHBoxLayout>
#include <QStackedWidget>

GameWidget::GameWidget() {
   const auto grid = new QGridLayout(this);
   const auto row = new QHBoxLayout(this);
   const auto rowWidget = new QWidget(this);

   timerLabel = new QLabel(this);
   menuButton = new QPushButton(this);
   gameView = new GameView(this);

   timerLabel->setText("00:00");
   timerLabel->setFixedWidth(100);

   menuButton->setText("Menu");
   menuButton->setFixedWidth(100);

   row->addWidget(menuButton);
   row->addStretch(1);
   row->addWidget(timerLabel);
   row->addStretch(1);
   row->addSpacing(100);

   rowWidget->setLayout(row);

   grid->addWidget(rowWidget,0,0,Qt::AlignTop);
   grid->addWidget(gameView,0,0);
   grid->setSpacing(0);
   grid->setContentsMargins(0, 0, 0, 0);
   // grid->set(0);


   rowWidget->raise();

   setLayout(grid);
}
