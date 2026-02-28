#include <QApplication> // to include the QApplication class
#include "app/main_window.h" // to include the MainWindow class


int main(int argc, char *argv[]){ /* argc and argv are Parse Qt-specific command-line options and 
                                        int main is the entry point of a C++ program */
    
    QApplication app(argc, argv); // creating the QApplication object
    MainWindow mainWindow; // creating the MainWindow object which will serve as the main window of the application
    mainWindow.show(); // displaying the main window
    return app.exec(); /* keepint the returning the exit code of the application so that rather than just a flash,
                            the application remains open until the user decides to close it */
}