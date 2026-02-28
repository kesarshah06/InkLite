#include "polygon.h"

Polygon::Polygon(const std::vector<QPointF>& points) : points_(points) {}

void Polygon::setPoints(const std::vector<QPointF>& points) {
    points_ = points;
}

std::vector<QPointF> Polygon::points() const {
    return points_;
}

bool Polygon::containsPoint(const QPointF& point) const{
    int n = points_.size();
    bool inside = false;
    for (int i = 0, j = n - 1; i < n; j = i++) {
        if (((points_[i].y() > point.y()) != (points_[j].y() > point.y())) &&
            (point.x() < (points_[j].x() - points_[i].x()) * (point.y() - points_[i].y()) / (points_[j].y() - points_[i].y()) + points_[i].x())) {
            inside = !inside;
        }
    }
    return inside;
}

void Polygon::draw(QPainter& painter) const {
    QPen pen(brushColor(), brushWidth());
    QBrush brush(fillColor());
    painter.setPen(pen);
    painter.setBrush(brush);
    painter.drawPolygon(points_.data(), points_.size());
}

void Polygon::drawBoundingBox(QPainter& painter) const {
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

    QPen pen(Qt::DashLine);
    pen.setColor(Qt::red);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(QRectF(QPointF(minX, minY), QPointF(maxX, maxY)));
} 

QString Polygon::toSVG() const {
    
    QString svg;
    svg += "<polygon points=\"";
    for (const auto& point : points_) {
        svg += QString::number(point.x()) + "," +
                QString::number(point.y()) + " ";
    }
    svg += "\" ";
    svg += "stroke=\"" + brushColor().name() + "\" ";
    svg += "stroke-width=\"" + QString::number(brushWidth()) + "\" ";
    svg += "fill=\"" + fillColor().name() + "\" ";
    svg += "/>\n";
    return svg;
}

void Polygon::populatePropertyDialog(PropertyDialog* dialog) {
    QLayout* layout = dialog->layout();

    QLabel* infoLabel = new QLabel("Polygon with " + QString::number(points_.size()) + " points.", dialog);
    layout->addWidget(infoLabel);

    auto* cancelButton = new QPushButton("Cancel", dialog);
    layout->addWidget(cancelButton);

    QObject::connect(cancelButton, &QPushButton::clicked,
        [dialog]() {
            dialog->close();
        });
}

void Polygon::copyFrom(const GraphicObject& other) {
    const Polygon* otherPolygon = dynamic_cast<const Polygon*>(&other);
    if (otherPolygon) {
        setPoints(otherPolygon->points());
        setBrushColor(otherPolygon->brushColor());
        setFillColor(otherPolygon->fillColor());
        setBrushWidth(otherPolygon->brushWidth());
    }
}

void Polygon::setnewPos(double x, double y) {
    if (points_.empty()) return;
    double deltaX = x - points_[0].x();
    double deltaY = y - points_[0].y();
    for (auto& point : points_) {
        point.setX(point.x() + deltaX);
        point.setY(point.y() + deltaY);
    }
}

std::shared_ptr<GraphicObject> Polygon::clone() const {
    return std::make_shared<Polygon>(*this);
}

QPointF Polygon::boundingBox() const {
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

void Polygon::setendPos(double x, double y)
{
    if (points_.empty()) return;

    double minX = points_[0].x();
    double minY = points_[0].y();

    for (const auto& p : points_) {
        minX = std::min(minX, p.x());
        minY = std::min(minY, p.y());
    }

    QPointF bottomRight = boundingBox();  
    double oldWidth  = bottomRight.x() - minX;
    double oldHeight = bottomRight.y() - minY;

    double newWidth  = x - minX;
    double newHeight = y - minY;

    if (oldWidth == 0 || oldHeight == 0) return;
    if (newWidth <= 0 || newHeight <= 0) return;

    double scaleX = newWidth / oldWidth;
    double scaleY = newHeight / oldHeight;

    for (auto& p : points_) {
        double nx = minX + (p.x() - minX) * scaleX;
        double ny = minY + (p.y() - minY) * scaleY;
        p = QPointF(nx, ny);
    }
}
