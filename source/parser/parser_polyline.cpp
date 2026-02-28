#include "svg_parser.h"

void addPolyline(std::shared_ptr<Diagram> diagram, std::map<std::string, std::string>& attrs){
    std::string point = attrs["points"];
    std::vector<QPointF> points;
    bool inx = true;
    bool iny = false;
    std::string x = "";
    std::string y = "";
    QPointF currPoint(0, 0);
    for(char ch : point){
        if(inx && !isspace(ch) && (isdigit(ch) || ch == '.' || ch == '-')){
            x += ch;
        }
        else if(ch == ','){
            inx = false;
            iny = true;
            currPoint.setX(std::stod(x));
            x.clear();
            y.clear();
        }
        else if(iny == true && !isspace(ch) && (isdigit(ch) || ch == '.' || ch == '-')){
            y += ch;
            currPoint.setY(std::stod(y));
        }
        else if(ch == ' '){
            iny = false;
            inx = true;
            currPoint.setY(std::stod(y));
            points.push_back(currPoint);
            y.clear();
            x.clear();
        }
    }
    if(point.size()){
        points.push_back(currPoint);
    }
    auto polyline = std::make_shared<Polyline>(points);

    polyline->setBrushColor(QColor(QString::fromStdString(attrs["stroke"])));
    polyline->setFillColor(QColor(QString::fromStdString(attrs["fill"])));
    polyline->setBrushWidth(std::stoi(attrs["stroke-width"]));

    diagram->addObject(polyline);
    //qDebug() << "polyline added" << "\n";
}