#ifndef OPTIONS_H
#define OPTIONS_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QSlider>
#include <QCheckBox>
#include <QLabel>
#include <QVBoxLayout>

class OptionsWidget : public QWidget {
    Q_OBJECT
public:
    explicit OptionsWidget(QWidget *parent = nullptr);
signals:
    void backClicked();
    void volumeChanged(int value);
    void muteToggled(bool muted);

private:
    QPushButton *backButton;
    QSlider *volumeSlider;
    QCheckBox *muteCheckBox;
    QLabel *volumeValueLabel;
};

#endif // OPTIONS_H
