#include "rectangle.h"

#include <QBrush>
#include <QPen>
#include <QPushButton>

// Constructor and Destructor
Rectangle::Rectangle(double x, double y, double width, double height, double rx, double ry)
    : lx_(x), ly_(y), width_(width), height_(height), rx_(rx), ry_(ry) {}

// setter functions
void Rectangle::setTopLeft(double x, double y) {
    lx_ = x;
    ly_ = y;
}

void Rectangle::setDimensions(double width, double height) {
    width_ = width;
    height_ = height;
}       

void Rectangle::setRadius(double rx, double ry) {
    rx_ = rx;
    ry_ = ry;
}

// getter functions
std::pair<double, double> Rectangle::topLeft() const {
    return {lx_, ly_};
}

std::pair<double, double> Rectangle::dimensions() const {
    return {width_, height_};
}   

std::pair<double, double> Rectangle::roundness() const {
    return {rx_, ry_};
}

bool Rectangle::containsPoint(const QPointF& point) const {
    double dx = point.x() - lx_;
    double dy = point.y() - ly_;
    return (dx >= 0 && dx <= width_ && dy >= 0 && dy <= height_);
}

// Draw the rectangle on the canvas
void Rectangle::draw(QPainter& painter) const { 

    QPen pen(brushColor());
    pen.setWidth(brushWidth());
    QBrush brush(fillColor());

    painter.setPen(pen);
    painter.setBrush(brush);
    painter.drawRoundedRect(lx_, ly_, width_, height_, rx_, ry_);
}

void Rectangle::drawBoundingBox(QPainter& painter) const {
    painter.drawRect(lx_ - 2, ly_ - 2, width_ + 4, height_ + 4);
}

// convert the rectangle to SVG format
QString Rectangle::toSVG() const {

    QString svg;

    svg += "<rect ";
    svg += "x=\"" + QString::number(lx_) + "\" ";
    svg += "y=\"" + QString::number(ly_) + "\" ";
    svg += "width=\"" + QString::number(width_) + "\" ";
    svg += "height=\"" + QString::number(height_) + "\" ";
    svg += "stroke=\"" + brushColor().name() + "\" ";
    svg += "stroke-width=\"" + QString::number(brushWidth()) + "\" ";
    svg += "fill=\"" + fillColor().name() + "\" ";
    svg += "rx=\"" + QString::number(rx_) + "\" ";
    svg += "ry=\"" + QString::number(ry_) + "\" ";
    svg += "/>\n";

    return svg;
    
}

std::shared_ptr<GraphicObject> Rectangle::clone() const {
    return std::make_shared<Rectangle>(*this);
}

void Rectangle::copyFrom(const GraphicObject& other) {
    const Rectangle& otherRectangle = dynamic_cast<const Rectangle&>(other);
    setTopLeft(otherRectangle.lx_, otherRectangle.ly_);
    setDimensions(otherRectangle.width_, otherRectangle.height_);
    setRadius(otherRectangle.rx_, otherRectangle.ry_);
    setBrushColor(other.brushColor());
    setFillColor(other.fillColor());
    setBrushWidth(other.brushWidth());
}

void Rectangle::setnewPos(double x, double y){
    double dx = x - (lx_ + width_ / 2);
    double dy = y - (ly_ + height_ / 2);
    lx_ += dx;
    ly_ += dy;
}

void Rectangle::setendPos(double x, double y){
    double newWidth = x - lx_;
    double newHeight = y - ly_;
    if (newWidth > 0 && newHeight > 0) {
        width_ = newWidth;
        height_ = newHeight;
    }
}