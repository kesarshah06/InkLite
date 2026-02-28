#include "hexagon.h"

// Constructor
Hexagon::Hexagon(double cx, double cy, double x, double y, double side)
    : cx_(cx), cy_(cy), x_(x), y_(y), side_(side) {}

bool Hexagon::containsPoint(const QPointF& point) const{
    const qreal PI = std::acos(-1);

    qreal angle_st = std::atan2(y_ - cy_, x_ - cx_);

    std::vector<QPointF> points(6);
    for (int i = 0; i < 6; ++i) {
        qreal angle = 2 * PI * i / 6;
        qreal x = cx_ + side_ * std::cos(angle + angle_st);
        qreal y = cy_ + side_ * std::sin(angle + angle_st);
        points[i] = QPointF(x, y);
    }

    for (int i = 0; i < 6; ++i) {
        const QPointF& a = points[i];
        const QPointF& b = points[(i + 1) % 6];
        double ex = b.x() - a.x();
        double ey = b.y() - a.y();
        double px = point.x() - a.x();
        double py = point.y() - a.y();
        double cross = ex * py - ey * px;
        if (cross < 0) {   
            return false;
        }
    }

    return true;
} 

// draw the hexagon on the canvas
void Hexagon::drawBoundingBox(QPainter& painter) const {
    const qreal PI = std::acos(-1);

    qreal angle_st = std::atan2(y_ - cy_, x_ - cx_);

    std::vector<QPointF> points(6);
    for (int i = 0; i < 6; ++i) {
        qreal angle = 2 * PI * i / 6;
        qreal x = cx_ + side_ * std::cos(angle + angle_st);
        qreal y = cy_ + side_ * std::sin(angle + angle_st);
        points[i] = QPointF(x, y);
    }

    qreal minX = points[0].x();
    qreal maxX = points[0].x();
    qreal minY = points[0].y();
    qreal maxY = points[0].y();

    for (const auto& p : points) {
        if (p.x() < minX) minX = p.x();
        if (p.x() > maxX) maxX = p.x();
        if (p.y() < minY) minY = p.y();
        if (p.y() > maxY) maxY = p.y();
    }

    painter.drawRect(minX, minY, maxX - minX, maxY - minY);
}

// property dialog for the hexagon, which allows the user to edit 
//the properties of the hexagon such as side length
void Hexagon::populatePropertyDialog(PropertyDialog* dialog) {
    QLayout* layout = dialog->layout();

    // Side Length
    QLabel* sideLabel = new QLabel("Side Length:", dialog);
    QSpinBox* sideSpinBox = new QSpinBox(dialog);
    sideSpinBox->setRange(1, 1000);
    sideSpinBox->setValue(sideLength());
    layout->addWidget(sideLabel);
    layout->addWidget(sideSpinBox);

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
    [this, dialog, sideSpinBox]() {
        std::shared_ptr<GraphicObject> before = nullptr;
        if(sideSpinBox->value() != side_){
            before = this->clone();
        }
        setSideLength(
            sideSpinBox->value()
        );
        std::shared_ptr<GraphicObject> after = this->clone();
        emit dialog->objectUpdated(before, after);
    });
    dialog->setLayout(layout);

}

std::shared_ptr<GraphicObject> Hexagon::clone() const {
    return std::make_shared<Hexagon>(*this);
}

void Hexagon::copyFrom(const GraphicObject& other) {
    const Hexagon& otherHexagon = dynamic_cast<const Hexagon&>(other);
    setCenter(otherHexagon.cx_, otherHexagon.cy_);
    setPosition(otherHexagon.x_, otherHexagon.y_);
    setSideLength(otherHexagon.side_);
    setBrushColor(other.brushColor());
    setFillColor(other.fillColor());
    setBrushWidth(other.brushWidth());
}

void Hexagon::setnewPos(double x, double y){
    double dx = x - cx_;
    double dy = y - cy_;
    cx_ += dx;
    cy_ += dy;
    x_ += dx;
    y_ += dy;
}

void Hexagon::setendPos(double x, double y){
    double dx = std::abs(x - cx_);
    if (dx <= 0) return;
    side_ = dx;
}