QT       -= gui

TARGET = LibraryUtils
TEMPLATE = lib
CONFIG += staticlib
CONFIG += c++11

QMAKE_CXXFLAGS += -std=c++11

SOURCES += libraryutils.cpp \
    filehandler.cpp

HEADERS += libraryutils.h \
    libraryitem.h \
    book.h \
    magazine.h \
    storage.h \
    filehandler.h
unix {
    target.path = /usr/lib
    INSTALLS += target
}
