QT += core testlib
QT -= gui
CONFIG += testcase console c++11
TARGET = tst_peermodel

INCLUDEPATH += ../../src
SOURCES += tst_peermodel.cpp ../../src/peermodel.cpp
HEADERS += ../../src/peermodel.h
