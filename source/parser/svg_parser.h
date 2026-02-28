#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "model/diagram.h"
#include "model/graphic_object.h"
#include "model/circle.h"
#include "model/rectangle.h"
#include "model/hexagon.h"
#include "model/line.h"
#include "model/polyline.h"
#include "model/text.h"
#include "model/polygon.h"
#include <iostream>
#include <cstring>
#include <string>
#include <map>
#include <cctype>
#include <QDebug>

std::shared_ptr<Diagram> svgParser(const std::string& path);
void addShape(std::shared_ptr<Diagram> diagram, const std::string& tag, std::map<std::string, std::string>& attrs);
void addPolyline(std::shared_ptr<Diagram> diagram, std::map<std::string, std::string>& attrs);
void addText(std::shared_ptr<Diagram> diagram, std::map<std::string, std::string>& attrs, const std::string& content);