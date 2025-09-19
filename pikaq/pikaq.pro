QT       += core gui multimedia multimediawidgets network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = PikachuPet
TEMPLATE = app

SOURCES += \
    main.cpp \
    pikachumainwindow.cpp

HEADERS += \
    pikachumainwindow.h

FORMS += \
    pikachumainwindow.ui

RESOURCES += \
    pikachu.qrc \
    pikachu.qrc

# 确保中文显示正常
QMAKE_CXXFLAGS += -utf-8

# 支持Windows系统托盘
win32 {
    LIBS += -luser32
}

DISTFILES +=
