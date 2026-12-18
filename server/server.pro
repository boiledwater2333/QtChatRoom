QT       += core gui widgets network

CONFIG += c++17

TARGET = chatserver
TEMPLATE = app

SOURCES += \
    main.cpp \
    serverwindow.cpp \
    chatserver.cpp \
    clientworker.cpp

HEADERS += \
    serverwindow.h \
    chatserver.h \
    clientworker.h

FORMS += \
    serverwindow.ui
