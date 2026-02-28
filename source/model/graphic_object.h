#pragma once

#include <QColor>
#include <QPainter>
#include <QString>
#include "property_dialog.h"
#include <QSpinBox>
#include <QLabel>
#include <QPushButton>

class GraphicObject {

public:

    GraphicObject();
    virtual ~GraphicObject() = default;
    virtual std::shared_ptr<GraphicObject> clone() const = 0;

    // setter functions
    void setBrushColor(const QColor& c);
    void setFillColor(const QColor& c);
    void setBrushWidth(int w);

    // getter functions
    QColor brushColor() const;
    QColor fillColor() const;
    int brushWidth() const;

    virtual void draw(QPainter& painter) const = 0;
    virtual void drawBoundingBox(QPainter& painter) const = 0;
    virtual bool containsPoint(const QPointF&) const = 0;
    virtual QString toSVG() const = 0;
    virtual void populatePropertyDialog(PropertyDialog* dialog) = 0;
    virtual void copyFrom(const GraphicObject& other) = 0;

    virtual void setnewPos(double x, double y) = 0;

    virtual void setendPos(double x, double y) = 0;

    virtual QPointF boundingBox() const = 0;



private:
    
    QColor brushColor_ = Qt::black;
    QColor fillColor_ = Qt::white;
    int brushWidth_ = 1;

};



