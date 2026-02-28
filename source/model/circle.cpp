#include "circle.h"

// Constructor and Destructor
Circle::Circle(double cx, double cy, double r)
    : cx_(cx), cy_(cy), r_(r) {}

// Draw the circle on the canvas
void Circle::draw(QPainter& painter) const{

    QPen pen(brushColor());
    pen.setWidth(brushWidth());
    QBrush brush(fillColor());

    painter.setPen(pen);
    painter.setBrush(brush);
    painter.drawEllipse(QPointF(cx_, cy_), r_, r_);

}

// this function draws the bounding box of the circle, which is used to show 
//the selection of the circle when it is selected
void Circle::drawBoundingBox(QPainter& painter) const {
    painter.drawRect(cx_ - r_, cy_ - r_, 2 * r_, 2 * r_);
}

// property dialog for the circle, which allows the user to 
//edit the properties of the circle such as center and radius
void Circle::populatePropertyDialog(PropertyDialog* dialog) {
    QLayout* layout = dialog->layout();

    // Center X
    QLabel* cxLabel = new QLabel("Center X:", dialog);
    QSpinBox* cxSpinBox = new QSpinBox(dialog);
    cxSpinBox->setRange(-10000, 10000);
    cxSpinBox->setValue(static_cast<int>(cx_));
    layout->addWidget(cxLabel);
    layout->addWidget(cxSpinBox);

    // Center Y
    QLabel* cyLabel = new QLabel("Center Y:", dialog);
    QSpinBox* cySpinBox = new QSpinBox(dialog);
    cySpinBox->setRange(-10000, 10000);
    cySpinBox->setValue(static_cast<int>(cy_));
    layout->addWidget(cyLabel);
    layout->addWidget(cySpinBox);

    // Radius
    QLabel* rLabel = new QLabel("Radius:", dialog);
    QSpinBox* rSpinBox = new QSpinBox(dialog);
    rSpinBox->setRange(0, 10000);
    rSpinBox->setValue(static_cast<int>(r_));
    layout->addWidget(rLabel);
    layout->addWidget(rSpinBox);

    // OK and Cancel buttons
    auto* okButton = new QPushButton("OK", dialog);
    layout->addWidget(okButton);

    auto* cancelButton = new QPushButton("Cancel", dialog);
    layout->addWidget(cancelButton);

    QObject::connect(cancelButton, &QPushButton::clicked,
        [dialog]() {
            dialog->close();
        });

    QObject::connect(okButton, &QPushButton::clicked,
        [this, dialog, cxSpinBox, cySpinBox, rSpinBox]() {
            std::shared_ptr<GraphicObject> before = nullptr;
            // if any of the properties have changed, a copy of the current state 
            //of the circle is created before updating the properties, and the objectUpdated signal 
            //is emitted with the before and after states of the circle to update the canvas 
            //and enable undo functionality.
            if(cxSpinBox->value() != cx_ || cySpinBox->value() != cy_ || rSpinBox->value() != r_){
                before = this->clone();
            }
            setCenter(
                cxSpinBox->value(),
                cySpinBox->value()
            );
            setRadius(
                rSpinBox->value()
            );
            std::shared_ptr<GraphicObject> after = this->clone();
            emit dialog->objectUpdated(before, after);
        });

    dialog->setLayout(layout);
}

// this function creates a copy of the circle object, which is used for undo and redo functionality
void Circle::copyFrom(const GraphicObject& other) {
    const Circle& otherCircle = dynamic_cast<const Circle&>(other);
    setCenter(otherCircle.cx_, otherCircle.cy_);
    setRadius(otherCircle.r_);
    setBrushColor(other.brushColor());
    setFillColor(other.fillColor());
    setBrushWidth(other.brushWidth());
}

void Circle::setnewPos(double x, double y){
    cx_ = x;
    cy_ = y;
}

QPointF Circle::boundingBox() const {
    return QPointF(cx_ + r_, cy_ + r_);
}

void Circle::setendPos(double x, double y){
    r_ = std::sqrt((x - cx_) * (x - cx_) + (y - cy_) * (y - cy_));
}

