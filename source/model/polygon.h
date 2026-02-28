#pragma once
#include "graphic_object.h"
#include <utility>
#include <QPen>
#include <QBrush>

class PropertyDialog;
class Polygon : public GraphicObject {

public:
    // constructor and Destructor
    Polygon(const std::vector<QPointF>& points);
    ~Polygon() override = default;

    // setter functions
    void setPoints(const std::vector<QPointF>& points);

    // getter functions
    std::vector<QPointF> points() const;

    bool containsPoint(const QPointF& point) const override;

    // draw the polygon on the canvas
    void draw(QPainter& painter) const override;
    void drawBoundingBox(QPainter& painter) const override;
    QPointF boundingBox() const;

    // convert the polygon to SVG format
    QString toSVG() const override;

    void populatePropertyDialog(PropertyDialog* dialog) override;

    std::shared_ptr<GraphicObject> clone() const override;

    void copyFrom(const GraphicObject& other) override;

    void setnewPos(double x, double y) override;

    void setendPos(double x, double y) override;

private:
    std::vector<QPointF> points_;

};