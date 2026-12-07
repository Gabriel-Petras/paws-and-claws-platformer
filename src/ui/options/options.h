#ifndef OPTIONS_H
#define OPTIONS_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QSlider>
#include <QCheckBox>
#include <QLabel>
#include <QVBoxLayout>
#include <QKeyEvent>
#include <QList>

#include "ui/asset_library/eAsset.h"
#include "ui/asset_library/AssetLibrary.h"

struct PlayerControls {
    Qt::Key up;
    Qt::Key left;
    Qt::Key right;
};

class OptionsWidget : public QWidget {
    Q_OBJECT
public:
    explicit OptionsWidget(QWidget *parent = nullptr);
signals:
    void backClicked();
    void volumeChanged(int value);
    void muteToggled(bool muted);
    void controlsChanged(const PlayerControls &p1, const PlayerControls &p2);
    void skinsChanged(eAsset p1Skin, eAsset p2Skin);

private:
    QPushButton *backButton;
    QSlider *volumeSlider;
    QCheckBox *muteCheckBox;
    QLabel *volumeValueLabel;

    enum class WaitingFor {
        None,
        P1_Up, P1_Left, P1_Right,
        P2_Up, P2_Left, P2_Right
    };

    void startRebind(WaitingFor action, QPushButton *btn);
    void updateKeyButtonsText();
    bool isKeyAlreadyUsed(Qt::Key key) const;

    PlayerControls p1Controls{Qt::Key_W, Qt::Key_A, Qt::Key_D};
    PlayerControls p2Controls{Qt::Key_Up, Qt::Key_Left, Qt::Key_Right};

    WaitingFor waitingFor = WaitingFor::None;

    QPushButton *p1UpBtn;
    QPushButton *p1LeftBtn;
    QPushButton *p1RightBtn;

    QPushButton *p2UpBtn;
    QPushButton *p2LeftBtn;
    QPushButton *p2RightBtn;

    void updateSkinPreviews();

    QList<eAsset> availableSkins{
        eAsset::CharactersCharacter1sprite1,
        eAsset::CharactersCharacter2sprite1,
        eAsset::CharactersCharacter3sprite1,
        eAsset::CharactersCharacter4sprite1,
        eAsset::CharactersCharacter5sprite1
    };
    int p1SkinIndex = 0;
    int p2SkinIndex = 0;

    QLabel *p1SkinPreview;
    QLabel *p2SkinPreview;

protected:
    void keyPressEvent(QKeyEvent *event) override;
};

#endif // OPTIONS_H
