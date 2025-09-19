/********************************************************************************
** Form generated from reading UI file 'chatwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHATWINDOW_H
#define UI_CHATWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ChatWindow
{
public:
    QPushButton *saveButton;
    QVBoxLayout *verticalLayout;
    QTextEdit *chatHistory;
    QHBoxLayout *horizontalLayout;
    QLineEdit *inputEdit;
    QPushButton *sendButton;
    QPushButton *clearButton;

    void setupUi(QWidget *ChatWindow)
    {
        if (ChatWindow->objectName().isEmpty())
            ChatWindow->setObjectName(QString::fromUtf8("ChatWindow"));
        ChatWindow->resize(1200, 1400);
        saveButton = new QPushButton(ChatWindow);
        saveButton->setObjectName(QString::fromUtf8("saveButton"));
        saveButton->setGeometry(QRect(1050, 10, 120, 30));
        verticalLayout = new QVBoxLayout(ChatWindow);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        chatHistory = new QTextEdit(ChatWindow);
        chatHistory->setObjectName(QString::fromUtf8("chatHistory"));

        verticalLayout->addWidget(chatHistory);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        inputEdit = new QLineEdit(ChatWindow);
        inputEdit->setObjectName(QString::fromUtf8("inputEdit"));

        horizontalLayout->addWidget(inputEdit);

        sendButton = new QPushButton(ChatWindow);
        sendButton->setObjectName(QString::fromUtf8("sendButton"));

        horizontalLayout->addWidget(sendButton);

        clearButton = new QPushButton(ChatWindow);
        clearButton->setObjectName(QString::fromUtf8("clearButton"));

        horizontalLayout->addWidget(clearButton);


        verticalLayout->addLayout(horizontalLayout);


        retranslateUi(ChatWindow);

        QMetaObject::connectSlotsByName(ChatWindow);
    } // setupUi

    void retranslateUi(QWidget *ChatWindow)
    {
        ChatWindow->setWindowTitle(QCoreApplication::translate("ChatWindow", "\346\231\272\350\203\275\350\201\212\345\244\251\346\234\272\345\231\250\344\272\272", nullptr));
        saveButton->setText(QCoreApplication::translate("ChatWindow", "\344\277\235\345\255\230\350\201\212\345\244\251\350\256\260\345\275\225", nullptr));
        chatHistory->setObjectName(QCoreApplication::translate("ChatWindow", "chatHistory", nullptr));
        inputEdit->setObjectName(QCoreApplication::translate("ChatWindow", "inputEdit", nullptr));
        inputEdit->setPlaceholderText(QCoreApplication::translate("ChatWindow", "\350\276\223\345\205\245\346\266\210\346\201\257...", nullptr));
        sendButton->setText(QCoreApplication::translate("ChatWindow", "\345\217\221\351\200\201", nullptr));
        clearButton->setText(QCoreApplication::translate("ChatWindow", "\346\270\205\347\251\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ChatWindow: public Ui_ChatWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHATWINDOW_H
