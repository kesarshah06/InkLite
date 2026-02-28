#include "line.h"

Line::Line(double x1, double y1, double x2, double y2)
    : x1_(x1), y1_(y1), x2_(x2), y2_(y2) {}

void Line::draw(QPainter& painter) const {
    QPen pen(brushColor());
    pen.setWidth(brushWidth());
    painter.setPen(pen);
    painter.drawLine(x1_, y1_,
                    x2_, y2_); // can use QPointF for more precision if needed
}

void Line::drawBoundingBox(QPainter& painter) const {
    double minX = std::min(x1_, x2_);
    double maxX = std::max(x1_, x2_);
    double minY = std::min(y1_, y2_);
    double maxY = std::max(y1_, y2_);
    painter.drawRect(minX, minY, maxX - minX, maxY - minY);
}

void Line::populatePropertyDialog(PropertyDialog* dialog) {
    QLayout* layout = dialog->layout();
    // X1 Coordinate
    QLabel* x1Label = new QLabel("X1 Coordinate:", dialog);
    QSpinBox* x1SpinBox = new QSpinBox(dialog);
    x1SpinBox->setRange(-10000, 10000);
    x1SpinBox->setValue(static_cast<int>(x1_));
    layout->addWidget(x1Label);
    layout->addWidget(x1SpinBox);

    // Y1 Coordinate
    QLabel* y1Label = new QLabel("Y1 Coordinate:", dialog);
    QSpinBox* y1SpinBox = new QSpinBox(dialog);
    y1SpinBox->setRange(-10000, 10000);
    y1SpinBox->setValue(static_cast<int>(y1_));
    layout->addWidget(y1Label);
    layout->addWidget(y1SpinBox);

    // X2 Coordinate
    QLabel* x2Label = new QLabel("X2 Coordinate:", dialog);
    QSpinBox* x2SpinBox = new QSpinBox(dialog);
    x2SpinBox->setRange(-10000, 10000);
    x2SpinBox->setValue(static_cast<int>(x2_));
    layout->addWidget(x2Label);
    layout->addWidget(x2SpinBox);

    // Y2 Coordinate
    QLabel* y2Label = new QLabel("Y2 Coordinate:", dialog);
    QSpinBox* y2SpinBox = new QSpinBox(dialog);
    y2SpinBox->setRange(-10000, 10000);
    y2SpinBox->setValue(static_cast<int>(y2_));
    layout->addWidget(y2Label);
    layout->addWidget(y2SpinBox);

    auto* okButton = new QPushButton("OK", dialog);
    layout->addWidget(okButton);

    auto* cancelButton = new QPushButton("Cancel", dialog);
    layout->addWidget(cancelButton);

    QObject::connect(cancelButton, &QPushButton::clicked,
        [dialog]() {
            dialog->close();
        });

    QObject::connect(okButton, &QPushButton::clicked,
        [this, dialog, x1SpinBox, y1SpinBox, x2SpinBox, y2SpinBox]() {
            std::shared_ptr<GraphicObject> before = nullptr;
            if(x1SpinBox->value() != x1_ || y1SpinBox->value() != y1_ ||
                x2SpinBox->value() != x2_ || y2SpinBox->value() != y2_) {
                before = this->clone();
            }
            setEndpoints(
                static_cast<double>(x1SpinBox->value()),
                static_cast<double>(y1SpinBox->value()),
                static_cast<double>(x2SpinBox->value()),
                static_cast<double>(y2SpinBox->value())
            );
            std::shared_ptr<GraphicObject> after = this->clone();
            emit dialog->objectUpdated(before, after);       
        });
    dialog->setLayout(layout);
}

std::shared_ptr<GraphicObject> Line::clone() const {
    return std::make_shared<Line>(*this);
}

void Line::copyFrom(const GraphicObject& other) {
    const Line& otherLine = dynamic_cast<const Line&>(other);
    setEndpoints(otherLine.x1_, otherLine.y1_, otherLine.x2_, otherLine.y2_);
    setBrushColor(other.brushColor());
    setFillColor(other.fillColor());
    setBrushWidth(other.brushWidth());
}

void Line::setnewPos(double x, double y){
    double dx = x2_ - x1_;
    double dy = y2_ - y1_;
    double oldMidX = (x1_ + x2_) / 2;
    double oldMidY = (y1_ + y2_) / 2;
    double newMidX = x;
    double newMidY = y;
    double offsetX = newMidX - oldMidX;
    double offsetY = newMidY - oldMidY;
    x1_ += offsetX;
    y1_ += offsetY;
    x2_ += offsetX;
    y2_ += offsetY;
    
}

QPointF Line::boundingBox() const {
    if(x1_ < x2_) return QPointF(x2_, y2_);
    else return QPointF(x1_, y1_);
}

void Line::setendPos(double x, double y){
    x2_ = x;
    y2_ = y;
}