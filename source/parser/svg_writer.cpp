#include "svg_writer.hpp"
#include <fstream>
#include <iostream>

void svgWriter(std::shared_ptr<Diagram> diagram, const std::string& path) {
    if (!diagram) return;

    std::ofstream outputFile(path);
    if (!outputFile.is_open()) {
        std::cout << "Error opening SVG file!" << std::endl;
        return;
    }

    outputFile << "<svg width=\"800\" height=\"600\">\n";

    const auto& objects = diagram->objects();
    for (const auto& obj : objects) {
        outputFile << "  " << obj->toSVG().toStdString() << "\n";
    }

    outputFile << "</svg>\n";
}

