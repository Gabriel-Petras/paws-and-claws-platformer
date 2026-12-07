#include "ui/game/game_widget/GameWidget.h"

#include <QStackedLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QDialog>
#include <QVBoxLayout>
#include <QFile>

GameWidget::GameWidget() {
   QFile styleFile(":/Styles/mainmenu.qss");
   if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
      this->setStyleSheet(QString::fromUtf8(styleFile.readAll()));
      styleFile.close();
   }
   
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

   //povezivanje tajmera iz GameView sa timerLabel
   connect(gameView, &GameView::timeUpdated, this, [this](int totalSeconds) {
      int minutes = totalSeconds / 60;
      int seconds = totalSeconds % 60;
      timerLabel->setText(QString("%1:%2")
                              .arg(minutes, 2, 10, QChar('0'))
                              .arg(seconds, 2, 10, QChar('0')));
   });

   connect(menuButton, &QPushButton::clicked, this, [this]() {
      gameView->pauseGame();

      QDialog pauseDialog(this);
      pauseDialog.setWindowTitle("Game Paused");
      pauseDialog.setModal(true);
      pauseDialog.setFixedSize(320, 360);
      pauseDialog.setAttribute(Qt::WA_StyledBackground, true);

      QFile styleFile(":/Styles/mainmenu.qss");
      if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
         pauseDialog.setStyleSheet(QString::fromUtf8(styleFile.readAll()));
         styleFile.close();
      }

      QVBoxLayout *dialogLayout = new QVBoxLayout(&pauseDialog);
      dialogLayout->setSpacing(15);
      dialogLayout->setContentsMargins(25, 25, 25, 25);

      QLabel *title = new QLabel("PAUSED", &pauseDialog);
      title->setObjectName("titleLabel");
      title->setAlignment(Qt::AlignCenter);
      dialogLayout->addWidget(title);

      QPushButton *resumeBtn   = new QPushButton("Resume", &pauseDialog);
      QPushButton *restartBtn  = new QPushButton("Restart Level", &pauseDialog);
      QPushButton *optionsBtn  = new QPushButton("Options", &pauseDialog);
      QPushButton *mainMenuBtn = new QPushButton("Main Menu", &pauseDialog);

      dialogLayout->addWidget(resumeBtn);
      dialogLayout->addWidget(restartBtn);
      dialogLayout->addWidget(optionsBtn);
      dialogLayout->addWidget(mainMenuBtn);

      connect(resumeBtn, &QPushButton::clicked, &pauseDialog, [&]() {
         pauseDialog.accept();
         gameView->resumeGame();
      });

      connect(restartBtn, &QPushButton::clicked, &pauseDialog, [&]() {
         pauseDialog.accept();
         gameView->restartGame();
         gameView->resumeGame();
      });

      connect(optionsBtn, &QPushButton::clicked, &pauseDialog, [&]() {
         pauseDialog.accept();
         emit openOptions();
      });

      connect(mainMenuBtn, &QPushButton::clicked, &pauseDialog, [&]() {
         pauseDialog.accept();
         emit returnToMainMenu();
      });

      if (pauseDialog.exec() == QDialog::Rejected) {
         gameView->resumeGame();
      }
   });
}
