#include "canvas.h"

// this function handles the mouse press event on the canvas, 
//which is used to start drawing a new shape, select an existing shape,
// move or resize a selected shape, or erase a shape depending on the current tool and mode in canvas.
void Canvas::mousePressEvent(QMouseEvent* event) {
    if (!diagram_) return;
    if (event->button() != Qt::LeftButton) return; 

    if(!selectedObject_) currentMode_ = Mode::Nothing;

    if(selectedObject_ && currentMode_ != Mode::Cut && currentMode_ != Mode::Copy && currentTool_ == Tool::Selection) {
        current_ = event->position();
        QPointF box = selectedObject_->boundingBox();
        currentTool_ = Tool::Selection;
        if(selectedObject_->containsPoint(current_)) {
            currentMode_ = Mode::Move;
            moveObj_ = selectedObject_->clone();
            //qDebug() << "Selected object at (" << current_.x() << ", " << current_.y() << ")\n";
        }
        // if the mouse is near the bounding box of the selected object, 
        //it is considered as a resize action
        double tolerance = 6.0;
        if (std::abs(current_.x() - box.x()) <= tolerance &&
            std::abs(current_.y() - box.y()) <= tolerance) {
            currentMode_ = Mode::Resize;
            // daving the current satate of the selected object before resizing,
            // which will be used for undoing the resize action
            moveObj_ = selectedObject_->clone();
            //qDebug() << "Selected object for resizing at (" << current_.x() << ", " << current_.y() << ")\n";
        }
        else {
            // if the mouse is not on the selected object, it is considered as a new selection action
            QPointF pos = event->position();
            selectedObject_ = nullptr;
            for (auto it = diagram_->objects().rbegin(); it != diagram_->objects().rend(); ++it) {
                if ((*it)->containsPoint(pos)) {
                    if(selectedObject_ != *it) selectedObject_ = *it;
                    fillColor_ = selectedObject_->fillColor();
                    strokeColor_ = selectedObject_->brushColor();
                    strokeWidth_ = selectedObject_->brushWidth();
                    emit shapeSelected();
                    break; 
                }
            }
            update();
            return;
        }
    }


    if(selectedObject_ && currentMode_ != Mode::Nothing) {
        //qDebug() << "Pasting object at (" << current_.x() << ", " << current_.y() << ")\n";
        current_ = event->position();
        if(currentMode_ == Mode::Cut) {
            cutAct();
        }
        else if(currentMode_ == Mode::Copy) {
            copyAct();
        }
        //pasteR_ = 0;
        return;
    }

    // if the current tool is selection and there is no selected object,
    //the mouse position is checked against all objects in the diagram to find 
    //if any object contains the mouse position, and if so, that object is selected and 
    //its properties are updated in the toolbar
    if(currentTool_ == Tool::Selection && currentMode_ == Mode::Nothing) {
        QPointF pos = event->position();
        selectedObject_ = nullptr;
        for (auto it = diagram_->objects().rbegin(); it != diagram_->objects().rend(); ++it) {
            if ((*it)->containsPoint(pos)) {
                if(selectedObject_ != *it) selectedObject_ = *it;
                fillColor_ = selectedObject_->fillColor();
                strokeColor_ = selectedObject_->brushColor();
                strokeWidth_ = selectedObject_->brushWidth();
                emit shapeSelected();
                break; 
            }
        }
        update();
        return;
    }

    selectedObject_ = nullptr;
    if(currentTool_ == Tool::Eraser){
        QPointF pos = event->position();
        for (auto it = diagram_->objects().rbegin(); it != diagram_->objects().rend(); ++it) {
            if ((*it)->containsPoint(pos)) {
                qDebug() << "Erasing object at (" << pos.x() << ", " << pos.y() << ")\n";
                //std::shared_ptr<GraphicObject> prevState = *it;
                addUndo(2, *it, *it, nullptr);
                diagram_->removeObject(*it);
                emit shapeAdded();
                update();
                break; 
            }
        }
        return;
    }

    // if current tool is not freehand or polyline and not currently drawing, the drawing state is set to true,
    //the starting position of the mouse is recorded, and the current position 
    //is initialized to the starting position. 
    else if(currentTool_ != Tool::Freehand && currentTool_ != Tool::Text && currentTool_ != Tool::Select && currentTool_ != Tool::Polyline && currentTool_ != Tool::Eraser){
        drawing_ = true;
        start_ = event->position();
        current_ = start_;
    }
    else if(currentTool_ == Tool::Text){
        emit takeTextInput();
        if(textString_.isEmpty()) return;
        start_ = event->position();
        auto text = std::make_shared<Text>(
            start_.x(),
            start_.y(),
            textString_,
            fontSize_,
            fontFamily_
        );
        text->setBrushColor(strokeColor_);
        text->setFillColor(fillColor_);
        text->setBrushWidth(strokeWidth_);
        qDebug() << "Adding text:" << textString_ << "at (" << start_.x() << ", " << start_.y() << ")";
        //std::shared_ptr<GraphicObject> newState = text->clone();
        addUndo(0, text, nullptr, text->clone());
        diagram_->addObject(text);
        emit shapeAdded();
        textString_.clear();
        //qDebug() << "Text added at (" << start_.x() << ", " << start_.y() << ")";
        update();
    }
    // for polyline, if the current tool is polyline and current drawing state is false, 
    //the drawing state is set to true,
    //the starting position of the mouse is recorded, the current position is initialized to the starting
    if(currentTool_ == Tool::Polyline && !drawing_){
        drawing_ = true;
        start_ = event->position();
        current_ = start_;
        polylinePoints_.clear();
        polylinePoints_.push_back(start_);
    }
    else if(currentTool_ == Tool::Polyline && drawing_){
        current_ = event->position();
        polylinePoints_.push_back(current_);
        update();
    }

    if(currentTool_ == Tool::Freehand && !drawing_){
        drawing_ = true;
        start_ = event->position();
        current_ = start_;
        polylinePoints_.clear(); 
        polylinePoints_.push_back(start_);
    }

}

// this function handles the mouse drag event on the canvas,
// which is used to update the current position of the mouse
void Canvas::mouseMoveEvent(QMouseEvent* event) {
    // if currently drawing a shape and the current tool is not selection or eraser,
    if (drawing_ && currentTool_ != Tool::Select && currentTool_ != Tool::Eraser && currentTool_ != Tool::Selection) {
        current_ = event->position();
        update();
    }
    // if there is a selected object and the current mode is move,
    //the current position of the mouse is set as the new position of the selected object
    if(!drawing_ && currentTool_ == Tool::Selection && selectedObject_ && currentMode_ == Mode::Move) {
        current_ = event->position();
        selectedObject_->setnewPos(current_.x(), current_.y());
        update();
    }

    // if there is a selected object and the current mode is resize,
    //the current position of the mouse is set as the new end position of the selected object
    if(!drawing_ && currentTool_ == Tool::Selection && selectedObject_ && currentMode_ == Mode::Resize) {
        current_ = event->position();
        selectedObject_->setendPos(current_.x(), current_.y());
        update();
    }

    // for freehand a new point is added to the polyline if the mouse has moved a certain distance from the last point,
    //which creates a smoother freehand drawing experience by preventing too many points from being added when the mouse is moved slightly.
    if(drawing_ && currentTool_ == Tool::Freehand && polylinePoints_.size() >= 1) {
        int flag = 0;
        current_ = event->position();
        int Ax = std::abs(current_.x() - polylinePoints_.back().x());
        int Ay = std::abs(current_.y() - polylinePoints_.back().y());
        if(Ax > 5 || Ay > 5) flag = 1;
        if(flag == 1) {
            polylinePoints_.push_back(current_);
            update();
        }
    }
}