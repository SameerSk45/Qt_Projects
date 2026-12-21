QT       += core gui # Adds the Qt Core and GUI modules required for the application

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets # Adds the Qt Widgets module when using Qt version 5 or later

CONFIG += c++11 # Enables C++11 features for the project

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp    # Specifies the C++ source files used in the project

HEADERS += \
    mainwindow.h       # Specifies the header files used in the project

FORMS += \
    mainwindow.ui    # Specifies the Qt Designer UI form used in the project

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin                  # Sets the deployment path for QNX systems
else: unix:!android: target.path = /opt/$${TARGET}/bin  # Sets the deployment path for Unix/Linux systems except Android
!isEmpty(target.path): INSTALLS += target               # Installs the application to the specified deployment path
