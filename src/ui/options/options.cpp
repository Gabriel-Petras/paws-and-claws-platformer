#include "ui/options/options.h"

OptionsWidget::OptionsWidget(QWidget *parent) : QWidget(parent) {
    setStyleSheet(R"(
        QWidget {
            background-color: #241b15; /* Topla tamno-braon pozadina */
            color: #f5e6d3;
            font-family: 'Courier New', monospace;
        }
        QLabel {
            color: #ff9933;
            font-size: 20px;
            font-weight: bold;
            background: transparent;
        }
        QPushButton {
            background-color: #f38b2b;
            color: #1e120a;
            border: 4px solid #8a3d08;
            border-radius: 0px; /* Oštre piksel ivice */
            font-size: 20px;
            font-weight: bold;
            padding: 10px 25px;
            min-width: 180px;
        }
        QPushButton:hover {
            background-color: #ffaa4c;
            border-color: #b3520e;
        }
        QPushButton:pressed {
            background-color: #c96a14;
            padding-top: 12px; /* Efekat pritiska dugmeta */
            padding-bottom: 8px;
        }
        /* Retro stil za Slajder (linija i kockasti klizač) */
        QSlider::groove:horizontal {
            border: 3px solid #8a3d08;
            height: 14px;
            background: #140d09;
        }
        QSlider::sub-page:horizontal {
            background: #f38b2b; /* Popunjeni deo slajdera */
            border: 3px solid #8a3d08;
        }
        QSlider::handle:horizontal {
            background: #ffd280;
            border: 3px solid #8a3d08;
            width: 18px;
            margin: -6px 0;
        }
        QSlider::handle:horizontal:hover {
            background: #ffffff;
        }
        /* Retro stil za CheckBox (Mute) */
        QCheckBox {
            font-size: 18px;
            font-weight: bold;
            color: #f5e6d3;
            spacing: 12px;
            background: transparent;
        }
        QCheckBox::indicator {
            width: 22px;
            height: 22px;
            border: 3px solid #8a3d08;
            background-color: #140d09;
        }
        QCheckBox::indicator:checked {
            background-color: #f38b2b;
        }
    )");

    setWindowTitle("Options");
    resize(600, 400);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);

    backButton = new QPushButton("Back to main menu", this);
    layout->addWidget(backButton);

    volumeValueLabel = new QLabel("Music Volume: 50%", this);
    volumeValueLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(volumeValueLabel);

    volumeSlider = new QSlider(Qt::Horizontal, this);
    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(50);
    volumeSlider->setFixedWidth(250);
    layout->addWidget(volumeSlider, 0, Qt::AlignCenter);

    muteCheckBox = new QCheckBox("Mute Music", this);
    layout->addWidget(muteCheckBox, 0, Qt::AlignCenter);

    connect(backButton, &QPushButton::clicked, this, [this]() {
        emit backClicked();
    });

    connect(volumeSlider, &QSlider::valueChanged, this, [this](int value) {
        volumeValueLabel->setText(QString("Music Volume: %1%").arg(value));
        emit volumeChanged(value);
    });

    connect(muteCheckBox, &QCheckBox::toggled, this, [this](bool checked) {
        volumeSlider->setDisabled(checked);
        emit muteToggled(checked);
    });

}