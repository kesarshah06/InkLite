#pragma once

#include "graphic_object.h"
#include <QString>
#include <QPointF> 
#include <QPen>
#include <QBrush>  
#include <cmath>
#include <vector>

class PropertyDialog;
class Hexagon : public GraphicObject {

public:

    // constructor and Destructor
    Hexagon(double cx, double cy, double x, double y, double side); // the radius is the distance from center to a vertex is equal to side length
    ~Hexagon() override = default;

    // setter functions
    void setCenter(double x, double y);
    void setSideLength(double side);
    void setPosition(double x, double y);

    // getter functions
    std::pair<double, double> center() const;
    std::pair<double, double> position() const;
    double sideLength() const;

    bool containsPoint(const QPointF& point) const override;

    // draw the hexagon on the canvas
    void draw(QPainter& painter) const override;
    void drawBoundingBox(QPainter& painter) const override;
    void drawUsingPoints(std::vector<QPointF>& points);

    // convert the hexagon to SVG format
    QString toSVG() const override;

    void populatePropertyDialog(PropertyDialog* dialog) override;

    std::shared_ptr<GraphicObject> clone() const override;

    void copyFrom(const GraphicObject& other) override;

    QPointF boundingBox() const;

    void setnewPos(double x, double y) override;

    void setendPos(double x, double y) override;

private:
    double cx_ = 0.0;
    double cy_ = 0.0;
    double x_ = 0.0;
    double y_ = 0.0;
    double side_ = 0.0;
};