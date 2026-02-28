#pragma once
#include <string>
#include <map>

struct SvgState {
    std::string tag, attr, value, content;
    std::map<std::string, std::string> attrs;

    bool inTag = false;
    bool inValue = false;
    bool inText = false;
    bool tagName = false;

    void resetAttrs() {
        attrs.clear();
        attrs["stroke-width"] = "1";
        attrs["fill"] = "white";
        attrs["stroke"] = "black";
    }
};
