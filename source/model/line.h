#pragma once

#include "graphic_object.h"
#include <QString>
#include <vector>
#include <QPainter>

class PropertyDialog;
class Line : public GraphicObject {

public:

    Line(double x1, double y1, double x2, double y2);
    ~Line() override = default;

    // setter and getter functions for endpoints
    void setEndpoints(double x1, double y1, double x2, double y2);
    std::vector<double> getEndpoints() const;

    bool containsPoint(const QPointF& point) const override;

    // drawing a line and converting it to SVG format
    void draw(QPainter& painter) const override;
    void drawBoundingBox(QPainter& painter) const override;
    QString toSVG() const override;

    void populatePropertyDialog(PropertyDialog* dialog) override;

    QPointF boundingBox() const;

    std::shared_ptr<GraphicObject> clone() const override;

    void copyFrom(const GraphicObject& other) override;

    void setnewPos(double x, double y) override;

    void setendPos(double x, double y) override;

private:
    double x1_ = 0.0;
    double y1_ = 0.0;
    double x2_ = 0.0;
    double y2_ = 0.0;
};
