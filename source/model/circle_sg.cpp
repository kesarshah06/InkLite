#include "circle.h"

//setter functions for the circle class, which are used to set the center and radius of the circle
void Circle::setCenter(double x, double y){
    cx_ = x;
    cy_ = y;
}

void Circle::setRadius(double r){
    r_ = r;
}

//getter functions for the circle class, which are used to get the center and radius of the circle
std::pair<double, double> Circle::center() const{
    return {cx_, cy_};
}

double Circle::radius() const{
    return r_;
}

bool Circle::containsPoint(const QPointF& point) const{
    double dx = point.x() - cx_;
    double dy = point.y() - cy_;
    double r = dx * dx + dy * dy;
    return r <= r_ * r_;
}

// this function generates the SVG representation of the circle, 
//which is used for exporting the diagram as an SVG file.
QString Circle::toSVG() const{

    QString svg;

    svg += "<circle ";
    svg += "cx=\"" + QString::number(cx_) + "\" ";
    svg += "cy=\"" + QString::number(cy_) + "\" ";
    svg += "r=\"" + QString::number(r_) + "\" ";
    svg += "stroke=\"" + brushColor().name() + "\" ";
    svg += "stroke-width=\"" + QString::number(brushWidth()) + "\" ";
    svg += "fill=\"" + fillColor().name() + "\" ";
    svg += "/>\n";

    return svg;
}

std::shared_ptr<GraphicObject> Circle::clone() const {
    return std::make_shared<Circle>(*this);
}
