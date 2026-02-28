#include "canvas.h"

// this function handles the mouse release event on the canvas,
void Canvas::mouseReleaseEvent(QMouseEvent* event) {
    //qDebug() << "Mouse released at (" << event->position().x() << ", " << event->position().y() << ")\n";
    if (!drawing_ && currentTool_ == Tool::Select) return;
    //qDebug() << "2\n";
    //qDebug() << "Current tool: " << static_cast<int>(currentTool_) << "\n";
    if(selectedObject_ && currentMode_ == Mode::Move) {
        current_ = event->position();
        selectedObject_->setnewPos(current_.x(), current_.y());
        //qDebug() << "Moved object to (" << current_.x() << ", " << current_.y() << ")\n";
        //qDebug() << "Selected object new position: (" << current_.x() << ", " << current_.y() << ")\n";
        addUndo(1, selectedObject_, moveObj_, selectedObject_->clone());
        moveObj_ = nullptr;
        emit shapeAdded();
        currentMode_ = Mode::Nothing;
        update();
        return;
    }
    // if currentMode is resize and there is a selected object, 
    //the current position of the mouse is set as the new end position of the selected object,
    // an undo action is added for the resize operation, the moveObj_ variable is reset to nullptr, 
    //the shapeAdded signal is emitted to update the canvas, the current mode is set to nothing, 
    //and the canvas is updated to reflect the changes.
    if(selectedObject_ && currentMode_ == Mode::Resize) {
        current_ = event->position();
        selectedObject_->setendPos(current_.x(), current_.y());
        addUndo(1, selectedObject_, moveObj_, selectedObject_->clone());
        moveObj_ = nullptr;
        emit shapeAdded();
        currentMode_ = Mode::Nothing;
        update();
        return;
    }
    //qDebug() << "3\n";
    if(currentTool_ == Tool::Circle){

        drawing_ = false;
        current_ = event->position();

        double dx = current_.x() - start_.x();
        double dy = current_.y() - start_.y();
        double r = std::sqrt(dx * dx + dy * dy);

        if (r > 2) {
            auto circle = std::make_shared<Circle>(
                start_.x(),
                start_.y(),
                r
            );
            circle->setBrushColor(strokeColor_);
            circle->setFillColor(fillColor_);
            circle->setBrushWidth(strokeWidth_);
            //qDebug() << "Adding circle at (" << start_.x() << ", " << start_.y() << ") with radius " << r;
            //std::shared_ptr<GraphicObject> newState = circle->clone();
            addUndo(0, circle, nullptr, circle->clone());
            diagram_->addObject(circle);
            emit shapeAdded();
        }
        
        update();
    }
    if(currentTool_ == Tool::Rect) {

        drawing_ = false;
        current_ = event->position();

        double x = std::min(start_.x(), current_.x());
        double y = std::min(start_.y(), current_.y());
        double w = std::abs(current_.x() - start_.x());
        double h = std::abs(current_.y() - start_.y());

        if (w > 2 && h > 2) {
            auto rectangle = std::make_shared<Rectangle>(
                x, y, w, h, 0, 0
            );
            rectangle->setBrushColor(strokeColor_);
            rectangle->setFillColor(fillColor_);
            rectangle->setBrushWidth(strokeWidth_);
            //qDebug() << "Adding rectangle at (" << x << ", " << y << ") with width " << w << " and height " << h;
            //std::shared_ptr<GraphicObject> newState = rectangle->clone();
            addUndo(0, rectangle, nullptr, rectangle->clone());
            diagram_->addObject(rectangle);
            emit shapeAdded();
        }

        update();
    }
    if(currentTool_ == Tool::Hexagon) {

        drawing_ = false;
        current_ = event->position();

        double dx = current_.x() - start_.x();
        double dy = current_.y() - start_.y();
        double r = std::sqrt(dx * dx + dy * dy);

        if (r > 2) {
            auto hexagon = std::make_shared<Hexagon>(
                start_.x(),
                start_.y(),
                current_.x(),
                current_.y(),
                r
            );
            hexagon->setBrushColor(strokeColor_);
            hexagon->setFillColor(fillColor_);
            hexagon->setBrushWidth(strokeWidth_);
            //qDebug() << "Adding hexagon at (" << start_.x() << ", " << start_.y() << ") with radius " << r;
            //std::shared_ptr<GraphicObject> newState = hexagon->clone();
            addUndo(0, hexagon, nullptr, hexagon->clone());
            diagram_->addObject(hexagon);
            emit shapeAdded();
        }
        
        update();
    }
    if(currentTool_ == Tool::Line) {

        drawing_ = false;
        current_ = event->position();
        
        auto line = std::make_shared<Line>(
            start_.x(),
            start_.y(),
            current_.x(),
            current_.y()
        );
        line->setBrushColor(strokeColor_);
        line->setFillColor(fillColor_);
        line->setBrushWidth(strokeWidth_);
        //std::shared_ptr<GraphicObject> newState = line->clone();
        addUndo(0, line, nullptr, line->clone());
        diagram_->addObject(line);
        emit shapeAdded();
        qDebug() << "Adding line from (" << start_.x() << ", " << start_.y() << ") to (" << current_.x() << ", " << current_.y() << ")";
        update();
    }

    if(currentTool_ == Tool::Freehand){
        drawing_ = false;
        current_ = event->position();
        polylinePoints_.push_back(current_);

        if (polylinePoints_.size() >= 2) {
            auto polyline = std::make_shared<Polyline>(polylinePoints_);
            polyline->setBrushColor(strokeColor_);
            polyline->setFillColor(fillColor_);
            polyline->setBrushWidth(strokeWidth_);
            //qDebug() << "Adding freehand line with" << polylinePoints_.size() << "points.";
            //std::shared_ptr<GraphicObject> newState = polyline->clone();
            addUndo(0, polyline, nullptr, polyline->clone());
            diagram_->addObject(polyline);
            emit shapeAdded();
        }

        polylinePoints_.clear();
        update();
    }
    //qDebug() << "3\n";
}