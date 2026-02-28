#include "text.h"

// setters for position and content
void Text::setContent(const QString& content) {
    content_ = content;
}

void Text::setSize(int fontsize) {
    fontsize_ = fontsize;
}

void Text::setStyle(const QString& fontfamily) {
    fontfamily_ = fontfamily;
}


void Text::setPosition(double x, double y) {
    x_ = x;
    y_ = y;
}

// getters for position and content
QString Text::getContent() const {
    return content_;
}

std::pair<double, double> Text::getPosition() const {
    return {x_, y_};
}

int Text::getSize() const {
    return fontsize_;
}

QString Text::getStyle() const {
    return fontfamily_;
}

bool Text::containsPoint(const QPointF& point) const {
    QFont font(fontfamily_);
    font.setPointSize(fontsize_);
    QFontMetrics metrics(font);

    double left   = x_;
    double right  = x_ + metrics.horizontalAdvance(content_);
    double top    = y_ - metrics.ascent();
    double bottom = y_ + metrics.descent();

    return point.x() >= left && point.x() <= right &&
            point.y() >= top  && point.y() <= bottom;
}

// Convert to SVG
QString Text::toSVG() const {
    QString svg;
    svg += "<text ";
    svg += "x=\"" + QString::number(x_) + "\" ";
    svg += "y=\"" + QString::number(y_) + "\" ";
    svg += "font-size=\"" + QString::number(fontsize_) + "\" ";
    svg += "font-family=\"" + fontfamily_ + "\" ";
    svg += "stroke=\"" + brushColor().name() + "\" ";
    svg += ">";
    svg += content_;
    svg += "</text>\n";
    return svg;
}

QPointF Text::boundingBox() const {
    QFont font(fontfamily_);
    font.setPointSize(fontsize_);
    QFontMetrics metrics(font);

    double left   = x_;
    double right  = x_ + metrics.horizontalAdvance(content_);
    double top    = y_ - metrics.ascent();
    double bottom = y_ + metrics.descent();

    return QPointF(right - left, bottom - top);
}