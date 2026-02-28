#include "polyline.h"

// Constructor
Polyline::Polyline(const std::vector<QPointF>& points)
    : points_(points) {}

bool Polyline::containsPoint(const QPointF& point) const{
    for (size_t i = 0; i < points_.size() - 1; ++i) {
        double Ax = point.x() - points_[i].x();
        double Ay = point.y() - points_[i].y();
        double Bx = points_[i + 1].x() - point.x();
        double By = points_[i + 1].y() - point.y();
        double ABx = points_[i + 1].x() - points_[i].x();
        double ABy = points_[i + 1].y() - points_[i].y();

        double A = sqrt(Ax * Ax + Ay * Ay);
        double B = sqrt(Bx * Bx + By * By);
        double AB = sqrt(ABx * ABx + ABy * ABy);

        if (A + B - AB <= 0.5) {
            return true;
        }
    }
    return false;
}

// draw the polyline on the canvas
void Polyline::draw(QPainter& painter) const {

    if (points_.size() < 2) {
        return;
    }

    QPen pen(brushColor());
    pen.setWidth(brushWidth());
    QBrush brush(fillColor());

    painter.setPen(pen);
    painter.setBrush(brush);

    painter.drawPolyline(points_.data(), static_cast<int>(points_.size()));
}

void Polyline::drawBoundingBox(QPainter& painter) const {
    if (points_.empty()) return;

    double minX = points_[0].x();
    double maxX = points_[0].x();
    double minY = points_[0].y();
    double maxY = points_[0].y();

    for (const auto& p : points_) {
        if (p.x() < minX) minX = p.x();
        if (p.x() > maxX) maxX = p.x();
        if (p.y() < minY) minY = p.y();
        if (p.y() > maxY) maxY = p.y();
    }

    painter.drawRect(minX, minY, maxX - minX, maxY - minY);
}

void Polyline::populatePropertyDialog(PropertyDialog* dialog) {
    QLayout* layout = dialog->layout();

    QLabel* infoLabel = new QLabel("Polyline with " + QString::number(points_.size()) + " points.", dialog);
    layout->addWidget(infoLabel);

    auto* cancelButton = new QPushButton("Cancel", dialog);
    layout->addWidget(cancelButton);

    QObject::connect(cancelButton, &QPushButton::clicked,
        [dialog]() {
            dialog->close();
        });
}

std::shared_ptr<GraphicObject> Polyline::clone() const {
    return std::make_shared<Polyline>(*this);
}

void Polyline::copyFrom(const GraphicObject& other) {
    const Polyline& otherPolyline = dynamic_cast<const Polyline&>(other);
    setPoints(otherPolyline.points_);
    setBrushColor(other.brushColor());
    setFillColor(other.fillColor());
    setBrushWidth(other.brushWidth());
}

void Polyline::setnewPos(double x, double y){
    if (points_.empty()) return;

    double oldMidX = (points_[0].x() + points_[points_.size() - 1].x()) / 2;
    double oldMidY = (points_[0].y() + points_[points_.size() - 1].y()) / 2;
    double offsetX = x - oldMidX;
    double offsetY = y - oldMidY;

    for (auto& point : points_) {
        point.setX(point.x() + offsetX);
        point.setY(point.y() + offsetY);
    }
}  

QPointF Polyline::boundingBox() const {
    if (points_.empty()) return QPointF(0, 0);

    double minX = points_[0].x();
    double maxX = points_[0].x();
    double minY = points_[0].y();
    double maxY = points_[0].y();

    for (const auto& p : points_) {
        if (p.x() < minX) minX = p.x();
        if (p.x() > maxX) maxX = p.x();
        if (p.y() < minY) minY = p.y();
        if (p.y() > maxY) maxY = p.y();
    }

    return QPointF(maxX, maxY);
}
