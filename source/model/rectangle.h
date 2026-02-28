#pragma once

#include "graphic_object.h"

class PropertyDialog;

class Rectangle : public GraphicObject {

public:

    Rectangle(double x, double y, double w, double h, double rx, double ry);
    ~Rectangle() override = default;

    // setter functions
    void setTopLeft(double x, double y);
    void setDimensions(double w, double h);
    void setRadius(double rx, double ry);

    // getter functions
    std::pair<double, double> topLeft() const;
    std::pair<double, double> dimensions() const;
    std::pair<double, double> roundness() const;

    bool containsPoint(const QPointF& point) const override;

    // override functions
    void draw(QPainter& painter) const override;
    void drawBoundingBox(QPainter& painter) const override;
    QPointF boundingBox() const;
    QString toSVG() const override;

    void populatePropertyDialog(PropertyDialog* dialog) override;

    std::shared_ptr<GraphicObject> clone() const override;

    void copyFrom(const GraphicObject& other) override;

    void setnewPos(double x, double y) override;

    void setendPos(double x, double y) override;

private:
    double lx_;
    double ly_;
    double rx_;
    double ry_;
    double width_;
    double height_;
};