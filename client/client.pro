QT       += core gui widgets network

CONFIG += c++17

TARGET = chatclient
TEMPLATE = app

SOURCES += \
    main.cpp \
    clientwindow.cpp

HEADERS += \
    clientwindow.h

FORMS += \
    clientwindow.ui
