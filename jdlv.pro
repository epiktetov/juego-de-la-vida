#!qmake -- Qt project file for jdlv
TARGET   = jdlv
HEADERS += jdlv.h   elmundo.h                 elvista.h   elenlace.h
SOURCES += jdlv.cpp elmundo.cpp elmundo-a.cpp elvista.cpp elenlace.cpp
macx {
  ICON = jdlv.icns
  QMAKE_INFO_PLIST = jdlv.Info.plist
  QMAKE_PKGINFO_TYPEINFO = "^epi"
  CONFIG += sdk_no_version_check warn_off
  lessThan(QT_MAJOR_VERSION,6) {
    QMAKE_LIBS_OPENGL=-framework OpenGL
} }
CONFIG += debug
#^keep until version 1.0
OBJECTS_DIR = obj
RESOURCES = jdlv.qrc
# - - - - - - - - - - - - - - - -
greaterThan(QT_MAJOR_VERSION,4) {
  QT += widgets
}
QT += network # QLocalServer (link to µMup07, see elenlace.cpp)
unix: QtPLATF = unix
macx: QtPLATF = macx
win32:QtPLATF = win32
QMAKE_CFLAGS   += -std=c99
QMAKE_CXXFLAGS += -DQtPLATF=\'\"$$QtPLATF\"\'

version.target = version.h
version.depends = .git $$HEADERS $$SOURCES
version.commands = @echo \"const char jdlvVERSION[]=\\\"\"\"`git describe --tags --dirty`\"\"\\\";\" >version.h;git status
QMAKE_EXTRA_TARGETS += version
PRE_TARGETDEPS += version.h
