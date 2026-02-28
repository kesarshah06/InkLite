#pragma once

#include <fstream>
#include <iostream>
#include "model/diagram.h"

void svgWriter(std::shared_ptr<Diagram> diagram, const std::string& path);
