#pragma once
#include <QMainWindow>
#include "canvas.h"
#include "model/diagram.h"
#include "model/circle.h"
#include "parser/svg_parser.h"
#include <QMenuBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QApplication>
#include <QMessageBox>
#include <QToolBar>
#include <QColorDialog>
#include <QInputDialog>
#include <QSpinBox>
#include <QToolButton>
#include <QHBoxLayout>
#include <QWidgetAction>
#include <QFontComboBox>
#include <QDockWidget>
#include <functional>
#include "parser/svg_writer.hpp"
#include "parser/svg_parser.h"
#include "model/property_dialog.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

    void setupMenus();
    void setupView();
    void setupToolBar1();
    void setupToolBar2();
    void sethelpandedit();

    //File Menu
    void openSvg();
    void newSvg();
    void saveSvg();
    void saveSvgAs();
    void closeApp();
    
    // Edit Menu
    void undo();
    void redo();

    // Help Menu
    void showHelp();

    void addCircle();
    void addRect();
    void addHex();
    void addLine();
    void addPoly();
    void addFreehand();
    void modify(bool change);

    void setStrokeColor();
    void setFillColor();
    void setStrokeWidth(); 

    QToolButton* createColorPreview(const QColor& initial, const QString& tooltip, std::function<void(const QColor&)> onChange);

private:
    Canvas* canvas;
    QString currentFilePath;
    bool isModified = false;
    PropertyDialog* propDialog_ = nullptr;
};

