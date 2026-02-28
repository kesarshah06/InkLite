#include "canvas.h"

// this file contains the implementation of the undo and redo functionality in canvas, which allows the user to undo and redo their actions on the canvas, such as adding, removing or modifying shapes.
// The undo and redo actions are implemented using two stacks of Action objects, which represent the actions
void Canvas::applyAction(const Action& action, bool undoing) {
    auto& objs = diagram_->objects();

    if(action.type == Action::Type::Add) {
        if (undoing) {
            objs.erase(std::remove(objs.begin(), objs.end(), action.object), objs.end());
        } else {
            objs.push_back(action.object);
        }
    } else if(action.type == Action::Type::Remove) {
        if (undoing) {
            objs.push_back(action.object);
        } else {
            objs.erase(std::remove(objs.begin(), objs.end(), action.object), objs.end());
        }
    } else if(action.type == Action::Type::Modify) {
        if (undoing) {
            action.object->copyFrom(*action.before);
        } else {
            action.object->copyFrom(*action.after);
        }
    }
}

// this function is called when the undo action is triggered, and it
// pops the last action from the undo stack, pushes it to the redo stack
void Canvas::undoAct() {
    if (undo.empty()) return;

    Action action = undo.top();
    undo.pop();
    redo.push(action);

    applyAction(action, /*undoing=*/true);
    update();
}

// this function is called when the redo action is triggered, and 
//it pops the last action from the redo stack, pushes it to the undo stack
void Canvas::redoAct() {
    if (redo.empty()) return;

    Action action = redo.top();
    redo.pop();
    undo.push(action);

    applyAction(action, /*undoing=*/false);
    update();
}

// this function is used to add a new action to the undo stack, 
//and it takes the type of action (add, modify or remove), the object involved in the action, 
//and the before and after states of the object for modify actions.
void Canvas::cutAct() {
    if(!selectedObject_) return;

    std::shared_ptr<GraphicObject> prevState = selectedObject_->clone();
    selectedObject_->setnewPos(current_.x(), current_.y());
    addUndo(1, selectedObject_, prevState, selectedObject_->clone());
    emit shapeAdded();
    update();
}

void Canvas::copyAct() {
    if(!selectedObject_) return;

    std::shared_ptr<GraphicObject> newObj = selectedObject_->clone();
    newObj->setnewPos(current_.x(), current_.y());
    addUndo(0, newObj, nullptr, newObj->clone());
    diagram_->addObject(newObj);
    emit shapeAdded();
    update();
}

