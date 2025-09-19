/********************************************************************************
** Form generated from reading UI file 'pikachumainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PIKACHUMAINWINDOW_H
#define UI_PIKACHUMAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_PikachuMainWindow
{
public:
    QAction *actionWeather;
    QAction *actionMusic;
    QAction *actionVideo;
    QAction *actionAlarm;
    QWidget *centralwidget;

    void setupUi(QMainWindow *PikachuMainWindow)
    {
        if (PikachuMainWindow->objectName().isEmpty())
            PikachuMainWindow->setObjectName(QString::fromUtf8("PikachuMainWindow"));
        PikachuMainWindow->resize(200, 200);
        actionWeather = new QAction(PikachuMainWindow);
        actionWeather->setObjectName(QString::fromUtf8("actionWeather"));
        actionMusic = new QAction(PikachuMainWindow);
        actionMusic->setObjectName(QString::fromUtf8("actionMusic"));
        actionVideo = new QAction(PikachuMainWindow);
        actionVideo->setObjectName(QString::fromUtf8("actionVideo"));
        actionAlarm = new QAction(PikachuMainWindow);
        actionAlarm->setObjectName(QString::fromUtf8("actionAlarm"));
        centralwidget = new QWidget(PikachuMainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        PikachuMainWindow->setCentralWidget(centralwidget);

        PikachuMainWindow->addAction(actionWeather);
        PikachuMainWindow->addAction(actionMusic);
        PikachuMainWindow->addAction(actionVideo);
        PikachuMainWindow->addAction(actionAlarm);

        retranslateUi(PikachuMainWindow);

        QMetaObject::connectSlotsByName(PikachuMainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *PikachuMainWindow)
    {
        PikachuMainWindow->setWindowTitle(QCoreApplication::translate("PikachuMainWindow", "\347\232\256\345\215\241\344\270\230\346\241\214\351\235\242\345\256\240\347\211\251", nullptr));
        actionWeather->setText(QCoreApplication::translate("PikachuMainWindow", "\345\244\251\346\260\224", nullptr));
        actionMusic->setText(QCoreApplication::translate("PikachuMainWindow", "\351\237\263\344\271\220", nullptr));
        actionVideo->setText(QCoreApplication::translate("PikachuMainWindow", "\350\247\206\351\242\221", nullptr));
        actionAlarm->setText(QCoreApplication::translate("PikachuMainWindow", "\351\227\271\351\222\237", nullptr));
    } // retranslateUi

};

namespace Ui {
    class PikachuMainWindow: public Ui_PikachuMainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PIKACHUMAINWINDOW_H
