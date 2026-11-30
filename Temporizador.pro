QT       += core gui multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS #QUIT_DEBUG

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    EncryptDecryptTextFiles/AboutWidget/Widgets/button.cpp \
    EncryptDecryptTextFiles/AboutWidget/Widgets/image.cpp \
    EncryptDecryptTextFiles/AboutWidget/Widgets/label.cpp \
    EncryptDecryptTextFiles/AboutWidget/aboutwidget.cpp \
    EncryptDecryptTextFiles/AboutWidget/littlefontlabel.cpp \
    EncryptDecryptTextFiles/FileTools1/FileTool1/files.cpp \
    EncryptDecryptTextFiles/YouCrypt/textfilescrypt.cpp \
    Settings/changeaudiowidget.cpp \
    Settings/changeviewwidget.cpp \
    Settings/settings.cpp \
    Settings/settingsfiles.cpp \
    Settings/settingswidget.cpp \
    TimeDisplayWidget/timedisplaylabel.cpp \
    TimeDisplayWidget/timedisplaylcdnumber.cpp \
    countingseconds.cpp \
    main.cpp \
    mainmenuwidget.cpp \
    myfiles.cpp \
    soundplaying.cpp \
    widget.cpp

HEADERS += \
    EncryptDecryptTextFiles/AboutWidget/Widgets/button.h \
    EncryptDecryptTextFiles/AboutWidget/Widgets/image.h \
    EncryptDecryptTextFiles/AboutWidget/Widgets/label.h \
    EncryptDecryptTextFiles/AboutWidget/aboutwidget.h \
    EncryptDecryptTextFiles/AboutWidget/littlefontlabel.h \
    EncryptDecryptTextFiles/FileTools1/FileTool1/files.h \
    EncryptDecryptTextFiles/YouCrypt/textfilescrypt.h \
    EncryptDecryptTextFiles/YouCrypt/youcrypt.hpp \
    Settings/changeaudiowidget.h \
    Settings/changeviewwidget.h \
    Settings/settings.h \
    Settings/settingsfiles.h \
    Settings/settingswidget.h \
    TimeDisplayWidget/itimedisplaywidget.h \
    TimeDisplayWidget/timedisplaylabel.h \
    TimeDisplayWidget/timedisplaylcdnumber.h \
    countingseconds.h \
    mainmenuwidget.h \
    myfiles.h \
    soundplaying.h \
    widget.h

FORMS += \
    Settings/changeaudiowidget.ui \
    Settings/changeviewwidget.ui \
    Settings/settingswidget.ui \
    mainmenuwidget.ui \
    widget.ui

TRANSLATIONS += \
    untitled_es_CU.ts

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    media.qrc

RC_ICONS += icon.ico
