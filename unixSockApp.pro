QT += quick quickcontrols2 network

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
        main.cpp \
        core/transport/unixsocketclient.cpp \
        core/transport/serverrulesmodel.cpp \
        core/transport/unixsocketserver.cpp \
        core/models/requesthistorymodel.cpp \
        core/models/requesthistoryproxymodel.cpp \
        core/models/clienttabstate.cpp \
        core/models/clienttabsmodel.cpp \
        core/ui/thememanager.cpp

HEADERS += \
        core/transport/unixsocketclient.h \
        core/transport/serverrulesmodel.h \
        core/transport/unixsocketserver.h \
        core/models/requesthistorymodel.h \
        core/models/requesthistoryproxymodel.h \
        core/models/clienttabstate.h \
        core/models/clienttabsmodel.h \
        core/ui/thememanager.h

RESOURCES += qml.qrc

# Additional import path used to resolve QML modules in Qt Creator's code model
QML_IMPORT_PATH =

# Additional import path used to resolve QML modules just for Qt Quick Designer
QML_DESIGNER_IMPORT_PATH =

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
