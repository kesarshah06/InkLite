#pragma once
#include "graphic_object.h"
#include <utility>
#include <QPen>
#include <QBrush>

class PropertyDialog;
class Circle : public GraphicObject {

public:

    Circle(double cx, double cy, double r);
    ~Circle() override = default;

    // setter functions
    void setCenter(double x, double y);
    void setRadius(double r);

    // getter functions
    std::pair<double, double> center() const;
    double radius() const;
    
    // override functions
    void draw(QPainter& painter) const override;
    QString toSVG() const override;
    void drawBoundingBox(QPainter& painter) const override;

    bool containsPoint(const QPointF& point) const override;

    void populatePropertyDialog(PropertyDialog* dialog) override;

    std::shared_ptr<GraphicObject> clone() const override;

    void copyFrom(const GraphicObject& other) override;

    QPointF boundingBox() const;

    void setendPos(double x, double y) override;

    void setnewPos(double x, double y) override;
    
private:
    double cx_ = 0.0;
    double cy_ = 0.0;
    double r_ = 0.0;
};

