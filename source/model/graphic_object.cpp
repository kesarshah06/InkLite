#include "graphic_object.h"

GraphicObject::GraphicObject() {}

// setter functions
void GraphicObject::setBrushColor(const QColor& c) {
    brushColor_ = c;
}
void GraphicObject::setFillColor(const QColor& c) {
    fillColor_ = c;
}
void GraphicObject::setBrushWidth(int w) {
    brushWidth_ = w;
}   

// getter functions
QColor GraphicObject::brushColor() const {
    return brushColor_;
}
QColor GraphicObject::fillColor() const {
    return fillColor_;
}
int GraphicObject::brushWidth() const {
    return brushWidth_;
}
