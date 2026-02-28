#include "main_window.h"

// setup function for help menu and edit menu (which is empty)
void MainWindow::sethelpandedit() {
    // Edit menu
    auto* editMenu = menuBar()->addMenu("Edit");
    // Help Menu
    auto* helpMenu = menuBar()->addMenu("Help");
    auto* helpAction = helpMenu->addAction("Help");
    connect(helpAction, &QAction::triggered, this, &MainWindow::showHelp);
}

// help dialog shows link to my github repo where the documentation and readme are
void MainWindow::showHelp() {
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Help");
    msgBox.setTextFormat(Qt::RichText); 
    msgBox.setText(
        "<h3>SVG Editor Help</h3>"
        "<p>This is a simple SVG editor built with Qt.</p>"
        "<p>"
        "Documentation and source code:<br>"
        //"<a href=\"https://github.com/kesarshah06\">"
        //"https://github.com/kesarshah06"
        //"</a>"
        "NO go figure out yourself bye...."
        "</p>"
    );
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.exec();
}


