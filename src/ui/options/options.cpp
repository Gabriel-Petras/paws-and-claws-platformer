#include <QFile>
#include <QDebug>

#include "ui/options/options.h"

OptionsWidget::OptionsWidget(QWidget *parent) : QWidget(parent) {
    setAttribute(Qt::WA_StyledBackground, true);
    QFile styleFile(":/Styles/mainmenu.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        this->setStyleSheet(QString::fromUtf8(styleFile.readAll()));
        styleFile.close();
    }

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

    QLabel *controlsTitle = new QLabel("Controls", this);
    controlsTitle->setAlignment(Qt::AlignCenter);
    layout->addWidget(controlsTitle);

    QGridLayout *controlsGrid = new QGridLayout();
    controlsGrid->setSpacing(10);

    QLabel *p1Header = new QLabel("Player 1", this);
    QLabel *p2Header = new QLabel("Player 2", this);
    p1Header->setAlignment(Qt::AlignCenter);
    p2Header->setAlignment(Qt::AlignCenter);

    controlsGrid->addWidget(p1Header, 0, 1);
    controlsGrid->addWidget(p2Header, 0, 2);

    controlsGrid->addWidget(new QLabel("Jump / Up:", this), 1, 0);
    controlsGrid->addWidget(new QLabel("Left:", this), 2, 0);
    controlsGrid->addWidget(new QLabel("Right:", this), 3, 0);

    p1UpBtn    = new QPushButton(this);
    p1LeftBtn  = new QPushButton(this);
    p1RightBtn = new QPushButton(this);

    p2UpBtn    = new QPushButton(this);
    p2LeftBtn  = new QPushButton(this);
    p2RightBtn = new QPushButton(this);

    controlsGrid->addWidget(p1UpBtn, 1, 1);
    controlsGrid->addWidget(p1LeftBtn, 2, 1);
    controlsGrid->addWidget(p1RightBtn, 3, 1);

    controlsGrid->addWidget(p2UpBtn, 1, 2);
    controlsGrid->addWidget(p2LeftBtn, 2, 2);
    controlsGrid->addWidget(p2RightBtn, 3, 2);

    layout->addLayout(controlsGrid);
    updateKeyButtonsText();

    QLabel *skinsTitle = new QLabel("Character Appearance", this);
    skinsTitle->setAlignment(Qt::AlignCenter);
    layout->addWidget(skinsTitle);

    //postavljanje objectName na dugmice za menjanje komande da bi se style primenio samo na taj objectName
    for (auto *btn : {p1UpBtn, p1LeftBtn, p1RightBtn, p2UpBtn, p2LeftBtn, p2RightBtn}) {
        btn->setFocusPolicy(Qt::NoFocus);
        btn->setObjectName("keyButton");
    }

    // Player 1 izbor skina
    QLabel *p1SkinLabel = new QLabel("Player 1", this);
    p1SkinLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(p1SkinLabel);

    QPushButton *p1PrevSkinBtn = new QPushButton("<", this);
    QPushButton *p1NextSkinBtn = new QPushButton(">", this);
    p1PrevSkinBtn->setMinimumWidth(50);
    p1NextSkinBtn->setMinimumWidth(50);
    p1PrevSkinBtn->setFocusPolicy(Qt::NoFocus);
    p1NextSkinBtn->setFocusPolicy(Qt::NoFocus);

    p1SkinPreview = new QLabel(this);
    p1SkinPreview->setFixedSize(64, 64);
    p1SkinPreview->setAlignment(Qt::AlignCenter);

    QHBoxLayout *p1SkinLayout = new QHBoxLayout();
    p1SkinLayout->setAlignment(Qt::AlignCenter);
    p1SkinLayout->addWidget(p1PrevSkinBtn);
    p1SkinLayout->addWidget(p1SkinPreview);
    p1SkinLayout->addWidget(p1NextSkinBtn);
    layout->addLayout(p1SkinLayout);

    // Player 2 izbor skina
    QLabel *p2SkinLabel = new QLabel("Player 2", this);
    p2SkinLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(p2SkinLabel);

    QPushButton *p2PrevSkinBtn = new QPushButton("<", this);
    QPushButton *p2NextSkinBtn = new QPushButton(">", this);
    p2PrevSkinBtn->setMinimumWidth(50);
    p2NextSkinBtn->setMinimumWidth(50);
    p2PrevSkinBtn->setFocusPolicy(Qt::NoFocus);
    p2NextSkinBtn->setFocusPolicy(Qt::NoFocus);

    p2SkinPreview = new QLabel(this);
    p2SkinPreview->setFixedSize(64, 64);
    p2SkinPreview->setAlignment(Qt::AlignCenter);

    QHBoxLayout *p2SkinLayout = new QHBoxLayout();
    p2SkinLayout->setAlignment(Qt::AlignCenter);
    p2SkinLayout->addWidget(p2PrevSkinBtn);
    p2SkinLayout->addWidget(p2SkinPreview);
    p2SkinLayout->addWidget(p2NextSkinBtn);
    layout->addLayout(p2SkinLayout);

    updateSkinPreviews();

    connect(p1PrevSkinBtn, &QPushButton::clicked, this, [this]() {
        p1SkinIndex = (p1SkinIndex - 1 + availableSkins.size()) % availableSkins.size();
        updateSkinPreviews();
        emit skinsChanged(availableSkins[p1SkinIndex], availableSkins[p2SkinIndex]);
    });
    connect(p1NextSkinBtn, &QPushButton::clicked, this, [this]() {
        p1SkinIndex = (p1SkinIndex + 1) % availableSkins.size();
        updateSkinPreviews();
        emit skinsChanged(availableSkins[p1SkinIndex], availableSkins[p2SkinIndex]);
    });
    connect(p2PrevSkinBtn, &QPushButton::clicked, this, [this]() {
        p2SkinIndex = (p2SkinIndex - 1 + availableSkins.size()) % availableSkins.size();
        updateSkinPreviews();
        emit skinsChanged(availableSkins[p1SkinIndex], availableSkins[p2SkinIndex]);
    });
    connect(p2NextSkinBtn, &QPushButton::clicked, this, [this]() {
        p2SkinIndex = (p2SkinIndex + 1) % availableSkins.size();
        updateSkinPreviews();
        emit skinsChanged(availableSkins[p1SkinIndex], availableSkins[p2SkinIndex]);
    });

    connect(p1UpBtn,    &QPushButton::clicked, this, [this]() { startRebind(WaitingFor::P1_Up, p1UpBtn); });
    connect(p1LeftBtn,  &QPushButton::clicked, this, [this]() { startRebind(WaitingFor::P1_Left, p1LeftBtn); });
    connect(p1RightBtn, &QPushButton::clicked, this, [this]() { startRebind(WaitingFor::P1_Right, p1RightBtn); });

    connect(p2UpBtn,    &QPushButton::clicked, this, [this]() { startRebind(WaitingFor::P2_Up, p2UpBtn); });
    connect(p2LeftBtn,  &QPushButton::clicked, this, [this]() { startRebind(WaitingFor::P2_Left, p2LeftBtn); });
    connect(p2RightBtn, &QPushButton::clicked, this, [this]() { startRebind(WaitingFor::P2_Right, p2RightBtn); });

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

void OptionsWidget::startRebind(WaitingFor action, QPushButton *btn) {
    updateKeyButtonsText();
    waitingFor = action;
    btn->setText("Press key...");
    this->setFocus();
}

void OptionsWidget::updateKeyButtonsText() {
    p1UpBtn->setText(QKeySequence(p1Controls.up).toString());
    p1LeftBtn->setText(QKeySequence(p1Controls.left).toString());
    p1RightBtn->setText(QKeySequence(p1Controls.right).toString());

    p2UpBtn->setText(QKeySequence(p2Controls.up).toString());
    p2LeftBtn->setText(QKeySequence(p2Controls.left).toString());
    p2RightBtn->setText(QKeySequence(p2Controls.right).toString());
}

bool OptionsWidget::isKeyAlreadyUsed(Qt::Key key) const {
    return p1Controls.up == key || p1Controls.left == key || p1Controls.right == key ||
           p2Controls.up == key || p2Controls.left == key || p2Controls.right == key;
}

void OptionsWidget::keyPressEvent(QKeyEvent *event) {
    if (waitingFor == WaitingFor::None) {
        QWidget::keyPressEvent(event);
        return;
    }

    Qt::Key newKey = static_cast<Qt::Key>(event->key());

    if (newKey == Qt::Key_Escape || isKeyAlreadyUsed(newKey)) {
        waitingFor = WaitingFor::None;
        updateKeyButtonsText();
        return;
    }

    switch (waitingFor) {
        case WaitingFor::P1_Up:    p1Controls.up    = newKey; break;
        case WaitingFor::P1_Left:  p1Controls.left  = newKey; break;
        case WaitingFor::P1_Right: p1Controls.right = newKey; break;
        case WaitingFor::P2_Up:    p2Controls.up    = newKey; break;
        case WaitingFor::P2_Left:  p2Controls.left  = newKey; break;
        case WaitingFor::P2_Right: p2Controls.right = newKey; break;
        default: break;
    }

    waitingFor = WaitingFor::None;
    updateKeyButtonsText();
    emit controlsChanged(p1Controls, p2Controls);
}

void OptionsWidget::updateSkinPreviews() {
    if (availableSkins.isEmpty()) return;

    QPixmap p1Pix = AssetLibrary::getAsset(availableSkins[p1SkinIndex]);
    p1SkinPreview->setPixmap(p1Pix.scaled(56, 56, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    QPixmap p2Pix = AssetLibrary::getAsset(availableSkins[p2SkinIndex]);
    p2SkinPreview->setPixmap(p2Pix.scaled(56, 56, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}