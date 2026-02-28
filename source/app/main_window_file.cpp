#include "main_window.h"

// setup function for file menu
void MainWindow::setupMenus() {
    // File Menu
    auto* fileMenu = menuBar()->addMenu("File");
    auto* newAction = fileMenu->addAction("New");
    auto* openAction = fileMenu->addAction("Open");
    auto* saveAction = fileMenu->addAction("Save");
    auto* saveAsAction = fileMenu->addAction("Save As");
    auto* closeAction = fileMenu->addAction("Close");
    connect(openAction, &QAction::triggered, this, &MainWindow::openSvg);
    connect(newAction, &QAction::triggered, this, &MainWindow::newSvg);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveSvg);
    connect(saveAsAction, &QAction::triggered, this, &MainWindow::saveSvgAs);
    connect(closeAction, &QAction::triggered, this, &MainWindow::closeApp);
}