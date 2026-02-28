#include "main_window.h"

// modify function to set the isModified flag, which is used to track if there are unsaved changes
// this is used for open close new operations to prompt the user to save changes
void MainWindow::modify(bool change) {
    isModified = change;
}

// functions to set the current tool in canvas, which is used to determine what shape to draw when the user clicks on the canvas
void MainWindow::addCircle() {
    canvas->setCurrentTool(Canvas::Tool::Circle);
}

void MainWindow::addRect() {
    canvas->setCurrentTool(Canvas::Tool::Rect);
}

void MainWindow::addHex() {
    canvas->setCurrentTool(Canvas::Tool::Hexagon);
}

void MainWindow::addLine() {
    canvas->setCurrentTool(Canvas::Tool::Line);
}

void MainWindow::addPoly() {
    canvas->setCurrentTool(Canvas::Tool::Polyline);
}

void MainWindow::addFreehand() {
    canvas->setCurrentTool(Canvas::Tool::Freehand);
}

// functions to set the stroke color, fill color and stroke width in canvas, 
//which are used to determine the properties of the shape being drawn
void MainWindow::setStrokeColor() {
    QColor c = QColorDialog::getColor(canvas->strokeColor(), this, "Stroke Color");

    if (c.isValid())
        canvas->setStrokeColor(c);
}

void MainWindow::setFillColor() {
    QColor c = QColorDialog::getColor(canvas->fillColor(), this, "Fill Color");

    if (c.isValid())
        canvas->setFillColor(c);
}

// function to open rgb based dialog to set the stroke and fill color
QToolButton* MainWindow::createColorPreview(
    const QColor& initial,
    const QString& tooltip,
    std::function<void(const QColor&)> onChange
) { // this is used to create a color preview button in the toolbar, 
    //which shows the current color and opens a color dialog when clicked
    auto* btn = new QToolButton();
    btn->setFixedSize(22, 22);
    btn->setToolTip(tooltip);

    auto update = [btn](const QColor& c) {
        btn->setStyleSheet(QString(
            "QToolButton { background:%1; border:1px solid black; }"
        ).arg(c.name()));
    };
    // update the button color to the initial color
    update(initial);

    QObject::connect(btn, &QToolButton::clicked, [=]() mutable {
        QColor c = QColorDialog::getColor(initial, btn, tooltip);
        if (!c.isValid()) return;
        update(c);
        onChange(c);
    });

    return btn;
}