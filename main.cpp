#include "mainwindow.h"   // Includes our own MainWindow class declaration from mainwindow.h

#include <QApplication>   // Includes the QApplication class provided by Qt

int main(int argc, char *argv[])     // Main function where the execution of the program starts
{
    QApplication a(argc, argv);     // Creates the Qt application object and initializes the application
    MainWindow w;                   // Creates an object named w for our MainWindow class
    w.show();   // Displays the MainWindow on the screen
    return a.exec();    // Starts Qt's event loop and keeps the application running
}
