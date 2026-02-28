#include "canvas.h"

// defined all the getter and setter functions for the canvas class, 
//which are used to get and set the current tool, mode, selected object, 
//text string, font properties, stroke color, fill color and stroke width in canvas.
void Canvas::setCurrentMode(Mode mode) {
    currentMode_ = mode;
}

Canvas::Mode Canvas::currentMode() const {
    return currentMode_;
}

void Canvas::setMoveObject(std::shared_ptr<GraphicObject> obj) {
    moveObj_ = obj;
}

std::shared_ptr<GraphicObject> Canvas::moveObject() const {
    return moveObj_;
}

std::shared_ptr<GraphicObject> Canvas::selectedObject() const {
    return selectedObject_;
}

QString Canvas::textString() const {
    return textString_;
}

QString Canvas::fontFamily() const {
    return fontFamily_;
}

int Canvas::fontSize() const {
    return fontSize_;
}

QColor Canvas::strokeColor() const {
    return strokeColor_;
}

QColor Canvas::fillColor() const {
    return fillColor_;
}

int Canvas::strokeWidth() const {
    return strokeWidth_;
}

std::shared_ptr<Diagram> Canvas::diagram() {
    return diagram_;
}

// clears the canvas by resetting the current tool to select, 
//clearing the selected object, clearing the undo and redo stacks, 
//and updating the canvas to reflect the changes
void Canvas::clearCanvas() {
    if (diagram_) {
        polylinePoints_.clear();
        textString_ = "";
        currentTool_ = Tool::Select;  
        currentMode_ = Mode::Nothing;
        selectedObject_ = nullptr; 
        undo = std::stack<Action>();
        redo = std::stack<Action>();
        update();
    }
}

// handling key press events in canvas, which are used to finalize polyline 
//drawing when the Enter key is pressed,
//or to cancel polyline drawing or cut/copy/move/resize mode when the Escape key is pressed. 
//If the key press event is not handled by these conditions, it is passed to
void Canvas::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Enter || event->key() == Qt::Key_Return) {
        enterPolylineDrawing(event);
        return;
    }

    if(event->key() == Qt::Key_Escape && currentTool_ == Tool::Polyline){
        escapePolylineDrawing(event);
        return;
    }

    if(event->key() == Qt::Key_Escape && currentMode_ != Mode::Nothing){
        currentMode_ = Mode::Nothing;
        update();
        return;
    }

    QWidget::keyPressEvent(event);
}

// this function is called when the Enter key is pressed during polyline drawing,
//and it finalizes the polyline by creating a new Polygon object with the collected points,
//setting its properties to match the current stroke color, fill color and stroke width in canvas,
//adding an undo action for the new polygon, adding the 
//polygon to the diagram, and emitting the shapeAdded signal to update the canvas.
void Canvas::enterPolylineDrawing(QKeyEvent* event) {
    if (!drawing_ || currentTool_ != Tool::Polyline)
        return;

    drawing_ = false;
    polylinePoints_.push_back(current_);

    if (polylinePoints_.size() >= 2) {
        auto polygon = std::make_shared<Polygon>(polylinePoints_);
        polygon->setBrushColor(strokeColor_);
        polygon->setFillColor(fillColor_);
        polygon->setBrushWidth(strokeWidth_);
        //qDebug() << "Adding polyline with" << polylinePoints_.size() << "points.";
        //std::shared_ptr<GraphicObject> newState = polyline->clone();
        addUndo(0, polygon, nullptr, polygon->clone());
        diagram_->addObject(polygon);
        emit shapeAdded();
    }

    polylinePoints_.clear();
    update();
}

// this function is called when the Escape key is pressed during polyline drawing,
//and it cancels the polyline drawing by clearing the collected 
//points and updating the canvas to reflect the changes.
void Canvas::escapePolylineDrawing(QKeyEvent* event) {
    if (!drawing_ || currentTool_ != Tool::Polyline)
        return;

    polylinePoints_.clear();
    update();
}
