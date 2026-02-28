#include "svg_parser.h"
using namespace std;

void addShape(std::shared_ptr<Diagram> diagram, const std::string& tag, std::map<std::string, std::string>& attrs) {
    if (tag == "circle") {
        auto circle = std::make_shared<Circle>(
            std::stod(attrs["cx"]),
            std::stod(attrs["cy"]),
            std::stod(attrs["r"])
        );

        circle->setBrushColor(QColor(QString::fromStdString(attrs["stroke"])));
        circle->setFillColor(QColor(QString::fromStdString(attrs["fill"])));
        circle->setBrushWidth(std::stoi(attrs["stroke-width"]));

        diagram->addObject(circle);
        //qDebug() << "circle added" << "\n";
    }
    else if (tag == "rect") {
        auto rectangle = std::make_shared<Rectangle>(
            std::stod(attrs["x"]),
            std::stod(attrs["y"]),
            std::stod(attrs["width"]),
            std::stod(attrs["height"]),
            std::stod(attrs["rx"]),
            std::stod(attrs["ry"])
        );

        rectangle->setBrushColor(QColor(QString::fromStdString(attrs["stroke"])));
        rectangle->setFillColor(QColor(QString::fromStdString(attrs["fill"])));
        rectangle->setBrushWidth(std::stoi(attrs["stroke-width"]));

        diagram->addObject(rectangle);
        //qDebug() << "rectangle added" << "\n";
    }
    else if (tag == "line"){
        auto line = std::make_shared<Line>(
            std::stod(attrs["x1"]),
            std::stod(attrs["y1"]),
            std::stod(attrs["x2"]),
            std::stod(attrs["y2"])
        );

        line->setBrushColor(QColor(QString::fromStdString(attrs["stroke"])));
        line->setFillColor(QColor(QString::fromStdString(attrs["fill"])));
        line->setBrushWidth(std::stoi(attrs["stroke-width"]));

        diagram->addObject(line);
        //qDebug() << "line added" << "\n";
    }
    else if (tag == "polygon"){
        std::string point = attrs["points"];
        std::vector<QPointF> points;
        bool inx = true;
        bool iny = false;
        std::string x = "";
        std::string y = "";

        for (char ch : point) {
            if (inx && !isspace(ch) && (isdigit(ch) || ch == '.' || ch == '-')) {
                x += ch;
            }
            else if (ch == ',') {
                inx = false;
                iny = true;
                points.push_back(QPointF(std::stod(x), 0));
                x.clear();
                y.clear();
            }
            else if (iny && !isspace(ch) && (isdigit(ch) || ch == '.' || ch == '-')) {
                y += ch;
            }
            else if (ch == ' ') {
                iny = false;
                inx = true;
                if (!y.empty()) {
                    points.back().setY(std::stod(y));
                }
                y.clear();
                x.clear();
            }
        }

        if (!x.empty() && !y.empty()) {
            points.push_back(QPointF(std::stod(x), std::stod(y)));
        }

        if (points.size() <= 1) return;

        auto dist2 = [](const QPointF& a, const QPointF& b) {
            double dx = a.x() - b.x();
            double dy = a.y() - b.y();
            return dx * dx + dy * dy;
        };

        if (points.size() == 6) {
            double side = dist2(points[0], points[1]);
            bool isHexagon = true;

            for (int i = 1; i < 6; ++i) {
                if (std::abs(dist2(points[i], points[(i + 1) % 6]) - side) > 1e-6) {
                    isHexagon = false;
                    break;
                }
            }

            if (!isHexagon) {
                auto polygon = std::make_shared<Polygon>(points);
                polygon->setBrushColor(QColor(QString::fromStdString(attrs["stroke"])));
                polygon->setFillColor(QColor(QString::fromStdString(attrs["fill"])));
                polygon->setBrushWidth(std::stoi(attrs["stroke-width"]));

                diagram->addObject(polygon);
                qDebug() << "polygon added";
                return;
            }

            auto hexagon = std::make_shared<Hexagon>(0, 0, 0, 0, 0);
            hexagon->drawUsingPoints(points);

            hexagon->setBrushColor(QColor(QString::fromStdString(attrs["stroke"])));
            hexagon->setFillColor(QColor(QString::fromStdString(attrs["fill"])));
            hexagon->setBrushWidth(std::stoi(attrs["stroke-width"]));

            diagram->addObject(hexagon);
        }
        else {
            auto polygon = std::make_shared<Polygon>(points);
            polygon->setBrushColor(QColor(QString::fromStdString(attrs["stroke"])));
            polygon->setFillColor(QColor(QString::fromStdString(attrs["fill"])));
            polygon->setBrushWidth(std::stoi(attrs["stroke-width"]));

            diagram->addObject(polygon);
            qDebug() << "polygon added";
        }

    }
    else if (tag == "polyline") {
        addPolyline(diagram, attrs);
    }
}