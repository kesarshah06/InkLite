#include "polyline.h"

// setter functions
void Polyline::setPoints(const std::vector<QPointF>& points) {
    points_ = points;
}

// getter functions
std::vector<QPointF> Polyline::points() const {
    return points_;
}   

// convert the polyline to SVG format
QString Polyline::toSVG() const {

    QString svg;
    svg += "<polyline points=\"";
    for (int i = 0; i < points_.size(); ++i) {
        if(i < points_.size() - 1) {
            svg += QString::number(points_[i].x()) + "," +
                QString::number(points_[i].y()) + " ";
        } else {
            svg += QString::number(points_[i].x()) + "," +
                QString::number(points_[i].y());
        }
    }
    svg += "\" ";
    svg += "stroke=\"" + brushColor().name() + "\" ";
    svg += "stroke-width=\"" + QString::number(brushWidth()) + "\" ";
    svg += "fill=\"none\" />\n";
    return svg;
}

void Polyline::setendPos(double x, double y)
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
