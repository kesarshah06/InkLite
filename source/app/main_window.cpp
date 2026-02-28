#include "main_window.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {

    // the main window contains a canvas, which is set as the central widget 
    //of the main window, and a property dialog, which is created but hidden by default
    canvas = new Canvas(this);
    setCentralWidget(canvas);
    std::shared_ptr<Diagram> d = std::make_shared<Diagram>();
    canvas->setDiagram(d);
    propDialog_ = new PropertyDialog(this);
    propDialog_->setWindowTitle("Properties");
    propDialog_->setModal(false);     
    propDialog_->hide();

    // calling setter function to set the different menu bars and tool bars in the main window, 
    //which are defined in the corresponding files
    setupMenus();
    setupToolBar2();
    setupToolBar1();
    sethelpandedit();
    setupView();
}

// this function sets up the view menu, which contains an action to toggle 
//the visibility of the property dialog
void MainWindow::setupView() {
    auto* viewMenu = menuBar()->addMenu("View");

    auto* togglePropAction = viewMenu->addAction("Show Property Dialog");
    togglePropAction->setCheckable(true);
    togglePropAction->setChecked(false);

    connect(togglePropAction, &QAction::toggled, this, [this](bool checked) {
        if (checked)
            propDialog_->show();
        else
            propDialog_->hide();
    });

    connect(propDialog_, &QDialog::finished, this, [togglePropAction]() {
        togglePropAction->setChecked(false);
    });



}