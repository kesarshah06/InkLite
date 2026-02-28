#pragma once

#include <memory>
#include <vector>
#include <algorithm>

#include "graphic_object.h"

class Diagram { 

public:

    Diagram() = default;
    Diagram(const Diagram& other);
    ~Diagram() = default;

    void addObject(std::shared_ptr<GraphicObject> obj);
    void removeObject(std::shared_ptr<GraphicObject> obj);
    std::vector<std::shared_ptr<GraphicObject>>& objects();
    const std::vector<std::shared_ptr<GraphicObject>>& objects() const;

private:
    std::vector<std::shared_ptr<GraphicObject>> objects_ = {};
};