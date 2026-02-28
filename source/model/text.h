#pragma once

#include "graphic_object.h"
#include <QString>
#include <QPainter>
#include <QPen>
#include <QLineEdit>
#include <QLayout>
#include <QLabel>
#include <QSpinBox>
#include <utility>

class PropertyDialog;

class Text : public GraphicObject {
public:
    Text(double x, double y, const QString& content, int fontsize, const QString& fontfamily);
    ~Text() override = default;

    // Setter functions
    void setContent(const QString& content);
    void setPosition(double x, double y);
    void setSize(int fontsize);
    void setStyle(const QString& fontfamily);

    // Getter functions
    QString getContent() const;
    std::pair<double, double> getPosition() const;
    int getSize() const;
    QString getStyle() const;

    bool containsPoint(const QPointF& point) const override;

    // Rendering and SVG serialization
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
    double x_ = 0.0;
    double y_ = 0.0;
    QString content_;
    QString fontfamily_;
    int fontsize_;
};
