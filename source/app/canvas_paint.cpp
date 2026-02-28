#include "canvas.h"

// this function handles the paint event on the canvas, which is used to draw all the shapes in the diagram
void Canvas::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    if (!diagram_) return;
    for (const auto& obj : diagram_->objects()) {
        obj->draw(painter);
    }
    if(selectedObject_){
        QPen pen(Qt::blue);
        pen.setStyle(Qt::DashLine);
        pen.setWidth(2);
        painter.setPen(pen);
        QBrush brush(Qt::transparent);
        painter.setBrush(brush);
        selectedObject_->drawBoundingBox(painter);
    }
    if(drawing_){
        if(currentTool_ == Tool::Circle){

            double dx = current_.x() - start_.x();
            double dy = current_.y() - start_.y();
            double r = std::sqrt(dx * dx + dy * dy);
            QPen pen(strokeColor_);
            pen.setWidth(strokeWidth_);
            QBrush brush(fillColor_);
            painter.setPen(pen);
            painter.setBrush(brush);
            painter.drawEllipse(QPointF(start_.x(), start_.y()), r, r);
        }
        if(currentTool_ == Tool::Rect) {
            double x = std::min(start_.x(), current_.x());
            double y = std::min(start_.y(), current_.y());
            double w = std::abs(current_.x() - start_.x());
            double h = std::abs(current_.y() - start_.y());
            QPen pen(strokeColor_);
            pen.setWidth(strokeWidth_);
            QBrush brush(fillColor_);

            painter.setPen(pen);
            painter.setBrush(brush);

            painter.drawRoundedRect(x, y, w, h, 0, 0);
        }
        if(currentTool_ == Tool::Hexagon) {

            double dx = current_.x() - start_.x();
            double dy = current_.y() - start_.y();
            double angle_st = std::atan2(dy, dx);
            double r = std::sqrt(dx * dx + dy * dy);

            const qreal PI = std::acos(-1);

            std::vector<QPointF> points(6);
            for (int i = 0; i < 6; ++i) {
                qreal angle = 2 * PI * i / 6;
                qreal x = start_.x() + r * std::cos(angle + angle_st);
                qreal y = start_.y() + r * std::sin(angle + angle_st);
                points[i] = QPointF(x, y);
            }
            QPolygonF poly;
            for (const auto& p : points) {
                poly << p;
            }
            QPen pen(strokeColor_);
            pen.setWidth(strokeWidth_);
            QBrush brush(fillColor_);

            painter.setPen(pen);
            painter.setBrush(brush);

            painter.drawPolygon(poly);
            
        }
        if(currentTool_ == Tool::Line) {
            QPen pen(strokeColor_);
            pen.setWidth(strokeWidth_);
            QBrush brush(fillColor_);

            painter.setPen(pen);
            painter.setBrush(brush);
            
            painter.drawLine(start_.x(), start_.y(),
                    current_.x(), current_.y());
        } 
        if(currentTool_ == Tool::Polyline && polylinePoints_.size() >= 1){
            QPen pen(strokeColor_);
            pen.setWidth(strokeWidth_);
            QBrush brush(fillColor_);

            painter.setPen(pen);
            painter.setBrush(brush);
            std::vector<QPointF> tempPoints = polylinePoints_;
            tempPoints.push_back(current_);
            painter.drawPolyline(tempPoints.data(), tempPoints.size());
        }
        if(currentTool_ == Tool::Freehand && polylinePoints_.size() >= 1) {
            QPen pen(strokeColor_);
            pen.setWidth(strokeWidth_);
            QBrush brush(fillColor_);

            painter.setPen(pen);
            painter.setBrush(brush);
            std::vector<QPointF> tempPoints = polylinePoints_;
            tempPoints.push_back(current_);
            painter.drawPolyline(tempPoints.data(), tempPoints.size());
        }
    }
}