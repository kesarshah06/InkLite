#include "main_window.h"

// all the functions related to file menu and help menu are defined here, to keep main_window.cpp clean and organized
void MainWindow::openSvg() {
    if(isModified){
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(
            this, "Unsaved Changes", "The current file has unsaved changes.\nDo you want to save them?",
            QMessageBox::Save | QMessageBox::Cancel
        );
        if (reply == QMessageBox::Save) {
            saveSvg();
        }
    }
    QString path = QFileDialog::getOpenFileName(
        this,
        "Open",
        "",
        "SVG Files (*.svg)"
    );
    if (path.isEmpty()) return;
    canvas->clearCanvas();
    currentFilePath = path;
    std::shared_ptr<Diagram> d = svgParser(path.toStdString());
    if (!d) return;
    canvas->setDiagram(d);
    isModified = false;
}

void MainWindow::newSvg() {
    if(isModified){
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(
            this, "Unsaved Changes", "The current file has unsaved changes.\nDo you want to save them?",
            QMessageBox::Save | QMessageBox::Cancel
        );
        if (reply == QMessageBox::Save) {
            saveSvg();
        }
    }
    canvas->clearCanvas();
    std::shared_ptr<Diagram> d = std::make_shared<Diagram>();
    currentFilePath.clear();
    canvas->setDiagram(d);
    isModified = false;
}

void MainWindow::saveSvg() {
    if (currentFilePath.isEmpty()) {
        saveSvgAs();
        return;
    }
    if (!canvas->diagram()) return;
    canvas->setCurrentTool(Canvas::Tool::Select);
    svgWriter(canvas->diagram(), currentFilePath.toStdString());
    isModified = false;
}

void MainWindow::closeApp(){
    if(isModified){
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(
            this, "Unsaved Changes", "The current file has unsaved changes.\nDo you want to save them?",
            QMessageBox::Save | QMessageBox::Cancel
        );
        if (reply == QMessageBox::Save) {
            saveSvg();
        }
    }
    QApplication::quit();
}
void MainWindow::saveSvgAs() {
    if (!canvas->diagram()) return;
    QString path = QFileDialog::getSaveFileName(
        this, "Save SVG", "", "SVG Files (*.svg)");
    if (path.isEmpty()) return;
    if (!path.endsWith(".svg")) path += ".svg";
    currentFilePath = path;
    canvas->setCurrentTool(Canvas::Tool::Select);
    svgWriter(canvas->diagram(), path.toStdString());
    isModified = false;
}