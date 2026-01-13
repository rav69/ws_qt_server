QT += quick websockets

SOURCES += \
        main.cpp \
        websocketserver.cpp

HEADERS += \
    websocketserver.h

resources.prefix = /$${TARGET}
RESOURCES += resources.qrc

# # Additional import path used to resolve QML modules in Qt Creator's code model
# QML_IMPORT_PATH =

# # Additional import path used to resolve QML modules just for Qt Quick Designer
# QML_DESIGNER_IMPORT_PATH =

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


# android {
#     # Копирование QML файлов
#     OTHER_FILES += $$files(*.qml, true)

#     # Указание папки с QML
#     assets.files = $$PWD/qml
#     assets.path = /assets/.
#     INSTALLS += assets
# }
