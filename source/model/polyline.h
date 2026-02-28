#pragma once

#include "graphic_object.h"
#include <QString>
#include <QPointF>
#include <QPen>
#include <QBrush>
#include <vector>

class Polyline : public GraphicObject {

public:

    // constructor and Destructor
    Polyline(const std::vector<QPointF>& points);
    ~Polyline() override = default;

    // setter functions
    void setPoints(const std::vector<QPointF>& points);

    // getter functions
    std::vector<QPointF> points() const;

    bool containsPoint(const QPointF& point) const override;

    // draw the polyline on the canvas
    void draw(QPainter& painter) const override;
    void drawBoundingBox(QPainter& painter) const override;

    // convert the polyline to SVG format
    QString toSVG() const override;

    void populatePropertyDialog(PropertyDialog* dialog) override;

    std::shared_ptr<GraphicObject> clone() const override;

    void copyFrom(const GraphicObject& other) override;

    void setnewPos(double x, double y) override;

    void setendPos(double x, double y) override;

    QPointF boundingBox() const;    

private:
    std::vector<QPointF> points_;
};