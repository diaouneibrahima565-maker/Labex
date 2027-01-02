
#include <QApplication>

#include "mainwindow.h"

int main(int argc, char *argv[])
{
    // Initialize the Qt application
    QApplication app(argc, argv);

    // Create the main window
    MainWindow window;
    window.show();
    // Start the application event loop
    return app.exec();
}
