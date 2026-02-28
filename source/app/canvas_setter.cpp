#include "canvas.h"
#include <QDebug>

void Canvas::setDiagram(std::shared_ptr<Diagram> diagram) {
    diagram_ = diagram;
    update();  // triggers repaint
}

void Canvas::setStrokeColor(QColor strokeColor) {
    strokeColor_ = strokeColor;
    if(selectedObject_ && strokeColor_ != selectedObject_->brushColor()){
        std::shared_ptr<GraphicObject> prevState = selectedObject_->clone();
        //qDebug() << "Previous Stroke Color:" << prevState->brushColor();
        selectedObject_->setBrushColor(strokeColor_);
        //qDebug() << "New Stroke Color:" << selectedObject_->brushColor();
        addUndo(1, selectedObject_, prevState, selectedObject_->clone());
        shapeAdded();
        update();
    }
}

void Canvas::setFillColor(QColor fillColor) {
    fillColor_ = fillColor;
    if(selectedObject_ && fillColor_ != selectedObject_->fillColor()){
        std::shared_ptr<GraphicObject> prevState = selectedObject_->clone();
        //qDebug() << "Previous Fill Color:" << prevState->fillColor();
        selectedObject_->setFillColor(fillColor_);
        //qDebug() << "New Fill Color:" << selectedObject_->fillColor();
        //std::shared_ptr<GraphicObject> newState = selectedObject_->clone();
        addUndo(1, selectedObject_, prevState, selectedObject_->clone());
        shapeAdded();
        update();
    }
}

void Canvas::setStrokeWidth(int strokeWidth) {
    strokeWidth_ = strokeWidth;
    if(selectedObject_ && strokeWidth_ != selectedObject_->brushWidth()){
        std::shared_ptr<GraphicObject> prevState = selectedObject_->clone();
        //qDebug() << "Previous Stroke Width:" << prevState->brushWidth();
        selectedObject_->setBrushWidth(strokeWidth_);
        //qDebug() << "New Stroke Width:" << selectedObject_->brushWidth();
        //std::shared_ptr<GraphicObject> newState = selectedObject_->clone();
        addUndo(1, selectedObject_, prevState, selectedObject_->clone());
        shapeAdded();
        update();
    }
}

void Canvas::setCurrentTool(Tool tool) {
    currentTool_ = tool;
    if(tool != Tool::Selection){
        selectedObject_ = nullptr;
        update();
    }
}

void Canvas::setFontFamily(const QString& fontFamily) {
    fontFamily_ = fontFamily;
    if(selectedObject_){
        auto textObj = std::dynamic_pointer_cast<Text>(selectedObject_);
        if(textObj && fontFamily_ != textObj->getStyle()){
            std::shared_ptr<GraphicObject> prevState = textObj->clone();
            textObj->setStyle(fontFamily_);
            //std::shared_ptr<GraphicObject> newState = textObj->clone();
            addUndo(1, selectedObject_, prevState, selectedObject_->clone());
            shapeAdded();
            update();
        }
    }
}

void Canvas::setFontSize(int fontSize) {
    fontSize_ = fontSize;
    if(selectedObject_){
        auto textObj = std::dynamic_pointer_cast<Text>(selectedObject_);
        if(textObj && fontSize_ != textObj->getSize()){
            std::shared_ptr<GraphicObject> prevState = textObj->clone();
            //qDebug() << "Previous Font Size:" << prevState->getSize();
            textObj->setSize(fontSize_);
            //qDebug() << "New Font Size:" << textObj->getSize();
            //std::shared_ptr<GraphicObject> newState = textObj->clone();
            addUndo(1, selectedObject_, prevState, selectedObject_->clone());
            shapeAdded();
            update();
        }
    }
}

void Canvas::setTextString(const QString& textString) {
    textString_ = textString;
}

void Canvas::setSelectedObject(std::shared_ptr<GraphicObject> obj) {
    selectedObject_ = obj;
}

void Canvas::addUndo(int x, std::shared_ptr<GraphicObject> obj, std::shared_ptr<GraphicObject> before, std::shared_ptr<GraphicObject> after) {
    qDebug() << "Adding to undo stack";
    Action action;
    if(x == 0){
        action.type = Action::Type::Add;
    }
    else if(x == 1){
        action.type = Action::Type::Modify;
    }
    else{
        action.type = Action::Type::Remove;
    }
    action.object = obj;
    action.after = after;
    action.before = before;
    undo.push(action);
    while (!redo.empty()) {
        redo.pop();
    }
}