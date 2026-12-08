QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = LibraryApp
TEMPLATE = app

QMAKE_CXXFLAGS += -std=c++11

SOURCES += main.cpp\
        mainwindow.cpp

HEADERS  += mainwindow.h

FORMS    += mainwindow.ui

win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../LibraryUtils/release/ -lLibraryUtils
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../LibraryUtils/debug/ -lLibraryUtils
else:unix: LIBS += -L$$OUT_PWD/../LibraryUtils/ -lLibraryUtils

INCLUDEPATH += $$PWD/../LibraryUtils
DEPENDPATH += $$PWD/../LibraryUtils

win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../LibraryUtils/release/libLibraryUtils.a
else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../LibraryUtils/debug/libLibraryUtils.a
else:win32:!win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../LibraryUtils/release/LibraryUtils.lib
else:win32:!win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../LibraryUtils/debug/LibraryUtils.lib
else:unix: PRE_TARGETDEPS += $$OUT_PWD/../LibraryUtils/libLibraryUtils.a
