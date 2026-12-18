QT       += core gui widgets network

CONFIG += c++17

TARGET = chatserver
TEMPLATE = app

SOURCES += \
    main.cpp \
    serverwindow.cpp

HEADERS += \
    serverwindow.h

FORMS += \
    serverwindow.ui
