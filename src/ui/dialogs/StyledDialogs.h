#ifndef STYLED_DIALOGS_H
#define STYLED_DIALOGS_H

#include <QDialog>
#include <QDialogButtonBox>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

namespace StyledDialogs {
inline QString styleSheet()
{
    return R"(
        QDialog, QMessageBox {
            background-color: #67BFEA;
        }
        QLabel {
            color: #4A250C;
            font-family: "Press Start 2P";
            font-size: 9px;
        }
        QLabel#dialogTitle {
            color: #FFFDF7;
            font-size: 11px;
        }
        QLineEdit {
            color: #4A250C;
            background-color: #FFFDF7;
            border: 3px solid #D9A441;
            border-radius: 6px;
            padding: 8px;
            font-family: "Press Start 2P";
            font-size: 9px;
            selection-background-color: #D96B42;
        }
        QPushButton {
            min-width: 90px;
            min-height: 34px;
            color: #4A250C;
            background-color: #FFF4B8;
            border: 3px solid #D9A441;
            border-bottom-width: 6px;
            border-radius: 6px;
            padding: 6px 10px;
            font-family: "Press Start 2P";
            font-size: 8px;
        }
        QPushButton:hover {
            background-color: #FFE58A;
            border-color: #E4B44F;
        }
        QPushButton:pressed {
            border-top-width: 6px;
            border-bottom-width: 3px;
        }
        QPushButton#primaryButton {
            color: #FFFDF7;
            background-color: #55A85A;
            border-color: #347A38;
        }
        QPushButton#primaryButton:hover {
            background-color: #69BD6E;
        }
        QPushButton#dangerButton {
            color: #FFFDF7;
            background-color: #D96B42;
            border-color: #8E3E25;
        }
        QPushButton#dangerButton:hover {
            background-color: #E68153;
        }
    )";
}

inline QString askLevelName(QWidget *parent, const QString &currentName, bool &accepted)
{
    QDialog dialog(parent);
    dialog.setWindowTitle("Save Custom Level");
    dialog.setWindowFlags(dialog.windowFlags() & ~Qt::WindowContextHelpButtonHint);
    dialog.setMinimumWidth(390);
    dialog.setStyleSheet(styleSheet());

    auto *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(22, 18, 22, 18);
    layout->setSpacing(14);

    auto *title = new QLabel("SAVE CUSTOM LEVEL", &dialog);
    title->setObjectName("dialogTitle");
    layout->addWidget(title);

    auto *prompt = new QLabel("Choose a name for your level:", &dialog);
    layout->addWidget(prompt);

    auto *nameEdit = new QLineEdit(currentName, &dialog);
    nameEdit->setPlaceholderText("Level name");
    nameEdit->selectAll();
    layout->addWidget(nameEdit);

    auto *buttons = new QDialogButtonBox(&dialog);
    auto *saveButton = buttons->addButton("SAVE", QDialogButtonBox::AcceptRole);
    auto *cancelButton = buttons->addButton("CANCEL", QDialogButtonBox::RejectRole);
    saveButton->setObjectName("primaryButton");
    layout->addWidget(buttons);

    QObject::connect(saveButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    QObject::connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);

    accepted = dialog.exec() == QDialog::Accepted;
    return accepted ? nameEdit->text() : QString();
}

inline QMessageBox::StandardButton confirmDelete(QWidget *parent,
                                                  const QString &levelName)
{
    QMessageBox dialog(QMessageBox::Warning,
                       "Delete Custom Level",
                       QString("Delete \"%1\"?\nThis cannot be undone.").arg(levelName),
                       QMessageBox::Yes | QMessageBox::No,
                       parent);
    dialog.setWindowFlags(dialog.windowFlags() & ~Qt::WindowContextHelpButtonHint);
    dialog.setStyleSheet(styleSheet());
    dialog.setDefaultButton(QMessageBox::No);
    dialog.button(QMessageBox::Yes)->setText("DELETE");
    dialog.button(QMessageBox::Yes)->setObjectName("dangerButton");
    dialog.button(QMessageBox::No)->setText("CANCEL");
    return static_cast<QMessageBox::StandardButton>(dialog.exec());
}

inline void showMessage(QWidget *parent,
                        QMessageBox::Icon icon,
                        const QString &title,
                        const QString &message)
{
    QMessageBox dialog(icon, title, message, QMessageBox::Ok, parent);
    dialog.setWindowFlags(dialog.windowFlags() & ~Qt::WindowContextHelpButtonHint);
    dialog.setStyleSheet(styleSheet());
    dialog.button(QMessageBox::Ok)->setText("OK");
    dialog.exec();
}
}

#endif
