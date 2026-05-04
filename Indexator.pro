QT += core sql

CONFIG += c++11

TARGET = indexator
CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

SOURCES += main.cpp \
    config.cpp \
    databasehandler.cpp \
    filewalker.cpp \
    indexator.cpp \
    textprocessor.cpp

DISTFILES += \
    config.ini

HEADERS += \
    config.h \
    databasehandler.h \
    filewalker.h \
    indexator.h \
    textprocessor.h
