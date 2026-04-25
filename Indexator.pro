QT += core sql

CONFIG += c++11

TARGET = indexator
CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

SOURCES += main.cpp

DISTFILES += \
    config.ini
