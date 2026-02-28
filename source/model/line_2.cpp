#include "line.h"

void Line::setEndpoints(double x1, double y1, double x2, double y2) {
    x1_ = x1;
    y1_ = y1;
    x2_ = x2;
    y2_ = y2;
}

std::vector<double> Line::getEndpoints() const {
    return {x1_, y1_, x2_, y2_};
}

bool Line::containsPoint(const QPointF& point) const {
    double Ax = point.x() - x1_;
    double Ay = point.y() - y1_;
    double Bx = x2_ - point.x();
    double By = y2_ - point.y();
    double ABx = x2_ - x1_;
    double ABy = y2_ - y1_;

    double A = sqrt(Ax * Ax + Ay * Ay);
    double B = sqrt(Bx * Bx + By * By);
    double AB = sqrt(ABx * ABx + ABy * ABy);

    if(A + B - AB > 0.5) {
        return false;
    }
    return true;
}

QString Line::toSVG() const {
    QString svg;
    svg += "<line ";
    svg += "x1=\"" + QString::number(x1_) + "\" ";
    svg += "y1=\"" + QString::number(y1_) + "\" ";
    svg += "x2=\"" + QString::number(x2_) + "\" ";
    svg += "y2=\"" + QString::number(y2_) + "\" ";
    svg += "stroke=\"" + brushColor().name() + "\" ";
    svg += "stroke-width=\"" + QString::number(brushWidth()) + "\" ";
    svg += "/>\n";
    return svg;
}