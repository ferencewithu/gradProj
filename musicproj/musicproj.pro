QT       += core gui
QT       += multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    clip.cpp \
    main.cpp \
    mainwindow.cpp \
    trailer.cpp

HEADERS += \
    clip.h \
    mainwindow.h \
    trailer.h

FORMS += \
    clip.ui \
    mainwindow.ui \
    trailer.ui

INCLUDEPATH += $$PWD/include

LIBS +=  -L$$PWD/lib \
            -lavcodec \
            -lavdevice \
            -lavfilter \
           -lavformat \
           -lavutil \
           -lpostproc \
           -lswresample \
           -lswscale

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
