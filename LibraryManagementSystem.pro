TEMPLATE = subdirs

SUBDIRS += \
    LibraryUtils \
    LibraryApp

QMAKE_CXXFLAGS += -std=c++11
# OR
QMAKE_CXXFLAGS += -std=c++14
# OR
QMAKE_CXXFLAGS += -std=c++17
