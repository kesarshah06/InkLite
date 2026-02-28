#include "diagram.h"

Diagram::Diagram(const Diagram& other) {
    objects_.clear();
    for (const auto& obj : other.objects_) {
        objects_.push_back(obj->clone());
    }
}

void Diagram::addObject(std::shared_ptr<GraphicObject> obj) {
    objects_.push_back(obj);
}

void Diagram::removeObject(std::shared_ptr<GraphicObject> obj) {
    objects_.erase(
        std::remove(objects_.begin(), objects_.end(), obj), 
        objects_.end());
}

const std::vector<std::shared_ptr<GraphicObject>>& Diagram::objects() const {
    return objects_;
}

std::vector<std::shared_ptr<GraphicObject>>& Diagram::objects() {
    return objects_;
}

