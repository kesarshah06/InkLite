#include "svg_parser.h"

void addText(std::shared_ptr<Diagram> diagram, std::map<std::string, std::string>& attrs, const std::string& content) {
    if (attrs.count("x") && attrs.count("y")) {
        QString fontstyle = QString::fromStdString("Arial");
        int fontsize = 12;
        if(attrs["font-size"].size()) {fontsize = std::stoi(attrs["font-size"]);}
        if(attrs["font-family"].size()) {fontstyle = QString::fromStdString(attrs["font-family"]);}
        //qDebug() << fontsize << " " << fontstyle << "\n";
        auto text = std::make_shared<Text>(
            std::stod(attrs["x"]),
            std::stod(attrs["y"]),
            QString::fromStdString(content),
            fontsize,
            fontstyle
        );

        text->setBrushColor(QColor(QString::fromStdString(attrs["stroke"])));
        text->setFillColor(QColor(QString::fromStdString(attrs["fill"])));
        text->setBrushWidth(std::stoi(attrs["stroke-width"]));

        diagram->addObject(text);
    }
}