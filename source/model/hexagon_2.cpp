#include "hexagon.h"

// setter functions
void Hexagon::setCenter(double x, double y) {
    cx_ = x;
    cy_ = y;
}

void Hexagon::setSideLength(double side) {
    side_ = side;
} 

void Hexagon::setPosition(double x, double y) {
    x_ = x;
    y_ = y;
}

// getter functions
std::pair<double, double> Hexagon::center() const {
    return {cx_, cy_};
} 

std::pair<double, double> Hexagon::position() const {
    return {x_, y_};
}

double Hexagon::sideLength() const {
    return side_;
}

// convert the hexagon to SVG format
QString Hexagon::toSVG() const {

    QString svg;

    svg += "<polygon points=\"";
    qreal angle_st = std::atan2(y_ - cy_, x_ - cx_);
    for (int i = 0; i < 6; ++i) {
        qreal angle = 2 * M_PI * i / 6;
        qreal x = cx_ + side_ * std::cos(angle + angle_st);
        qreal y = cy_ + side_ * std::sin(angle + angle_st);
        svg += QString::number(x) + "," + QString::number(y) + " ";
    }
    svg += "\" ";
    svg += "stroke=\"" + brushColor().name() + "\" ";
    svg += "stroke-width=\"" + QString::number(brushWidth()) + "\" ";
    svg += "fill=\"" + fillColor().name() + "\" ";
    svg += "/>\n";

    return svg;
}

// this function draws the hexagon on the canvas using the QPainter object,
//which is called in the paintEvent function of the canvas class to render the hexagon on the canvas.
void Hexagon::drawUsingPoints(std::vector<QPointF>& points) {
    if(points.size() != 6) return;
    QPointF p1 = points[0];
    QPointF p2 = points[1];
    qreal dx = p1.x() - p2.x();
    qreal dy = p1.y() - p2.y();
    qreal side = qSqrt(qPow(dx, 2) + qPow(dy, 2));
    side_ = side;
    qreal cx = 0;
    qreal cy = 0;
    for(int i=0; i<6; i++){
        cx += points[i].x();
        cy += points[i].y();
    }
    cx_ = cx/6;
    cy_ = cy/6;
    x_ = p1.x();;
    y_ = p1.y();
    return;
}

void Hexagon::draw(QPainter& painter) const {
    QPen pen(brushColor());
    pen.setWidth(brushWidth());
    QBrush brush(fillColor());

    painter.setPen(pen);
    painter.setBrush(brush);

    const qreal PI = std::acos(-1);

    qreal angle_st = std::atan2(y_ - cy_, x_ - cx_);

    // calculate the vertices of the hexagon based on the center, side length and angle,
    // and store them in a vector of QPointF objects, which are then used to draw 
    //the hexagon using the drawPolygon function of the QPainter object
    std::vector<QPointF> points(6);
    for (int i = 0; i < 6; ++i) {
        qreal angle = 2 * PI * i / 6;
        qreal x = cx_ + side_ * std::cos(angle + angle_st);
        qreal y = cy_ + side_ * std::sin(angle + angle_st);
        points[i] = QPointF(x, y);
    }
    QPolygonF poly;
    for (const auto& p : points) {
        poly << p;
    }
    painter.drawPolygon(poly);
}

// this function checks if a given point is inside the hexagon by calculating 
//the vertices of the hexagon and using the containsPoint function of the QPolygonF 
//class to check if the point is inside the
QPointF Hexagon::boundingBox() const {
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

    return QPointF(maxX, maxY);
}

