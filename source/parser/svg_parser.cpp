
#include "svg_parser.h"

std::shared_ptr<Diagram> svgParser(const std::string& path) {
    std::shared_ptr<Diagram> diagram = std::make_shared<Diagram>();
    std::ifstream file(path);
    //qDebug() << "hello" << "\n";

    std::string tag, attr, value;
    std::map<std::string, std::string> attrs;
    std::string content = "";
    char c;
    bool inTag = false;
    bool inValue = false;
    bool inText = false;
    bool tagName = false;
    attrs["stroke-width"] = "1";
    attrs["fill"] = "white";
    attrs["stroke"] = "black";
    if (!file.is_open()) {
        qDebug() << "FAILED to open file:" << QString::fromStdString(path);
        return diagram;
    }

    while (file.get(c)) {
        if (c == '<' && !inText) {
            inTag = true;
            tagName = false;
            tag.clear();
            attrs.clear();
            attr.clear();
            value.clear();
            attrs["stroke-width"] = "1";
            attrs["fill"] = "white";
            attrs["stroke"] = "black";
        }
        else if (c == '>' && inTag && tag != "text") {
            inTag = false;
            addShape(diagram, tag, attrs);
            attrs["stroke-width"] = "1";
            attrs["fill"] = "white";
            attrs["stroke"] = "black";
        }
        else if (c == '>' && inTag && tag == "text") {
            inTag = false;
            inText = true;
            content.clear();
        }
        else if (inText) {
            if (c != '<') {
                content += c;
            }
            else {
                inText = false;
                inTag = true;
                tag.clear();
                tagName = false;
                addText(diagram, attrs, content);
                content.clear();
                attrs.clear();
                attr.clear();
                value.clear();
                attrs["stroke-width"] = "1";
                attrs["fill"] = "white";
                attrs["stroke"] = "black";
            }
        }

        else if (inTag) {
            if (isalpha(c) && tagName == false) {
                tag += c;
            }
            else if(c == ' ' && tagName == false){
                tagName = true;
            }
            else if (c == '=') {
                value.clear();
            }
            else if (c == '"') {
                if (inValue) {
                    attrs[attr] = value;
                    inValue = false;
                    attr.clear();
                }
                else{
                    inValue = true;
                }
            }
            else if (inValue) {
                value += c;
            }
            else if (!isspace(c)) {
                attr += c;
            }
        }
    }
    return diagram;
}
