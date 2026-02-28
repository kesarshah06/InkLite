#include "text.h"

// Constructor
Text::Text(double x, double y, const QString& content, int fontsize, const QString& fontfamily)
    : x_(x), y_(y), content_(content), fontsize_(fontsize), fontfamily_(fontfamily) {}

// Draw text
void Text::draw(QPainter& painter) const {
    QPen pen(brushColor());
    pen.setWidth(brushWidth());
    painter.setPen(pen);

    QFont font(fontfamily_);
    font.setPointSize(fontsize_);
    painter.setFont(font);

    painter.drawText(x_, y_, content_);
}

void Text::drawBoundingBox(QPainter& painter) const {
    QFont font(fontfamily_);
    font.setPointSize(fontsize_);
    QFontMetrics metrics(font);

    double left   = x_;
    double right  = x_ + metrics.horizontalAdvance(content_);
    double top    = y_ - metrics.ascent();
    double bottom = y_ + metrics.descent();

    painter.drawRect(left - 2, top - 2, right - left + 4, bottom - top + 4);
}

void Text::populatePropertyDialog(PropertyDialog* dialog) {
    QLayout* layout = dialog->layout();

    QLabel* contentLabel = new QLabel("Content:", dialog);
    QLineEdit* contentLineEdit = new QLineEdit(dialog);
    contentLineEdit->setText(content_);
    layout->addWidget(contentLabel);
    layout->addWidget(contentLineEdit);

    QLabel* xLabel = new QLabel("X Position:", dialog);
    QSpinBox* xSpinBox = new QSpinBox(dialog);
    xSpinBox->setRange(-10000, 10000);
    xSpinBox->setValue(static_cast<int>(x_));
    layout->addWidget(xLabel);
    layout->addWidget(xSpinBox);    

    QLabel* yLabel = new QLabel("Y Position:", dialog);
    QSpinBox* ySpinBox = new QSpinBox(dialog);
    ySpinBox->setRange(-10000, 10000);
    ySpinBox->setValue(static_cast<int>(y_));
    layout->addWidget(yLabel);
    layout->addWidget(ySpinBox);

    auto* okButton = new QPushButton("OK", dialog);
    layout->addWidget(okButton);

    QObject::connect(okButton, &QPushButton::clicked,
        [this, dialog, contentLineEdit, xSpinBox, ySpinBox]() {
            std::shared_ptr<GraphicObject> before = nullptr;
            if(contentLineEdit->text() != content_ || 
                static_cast<double>(xSpinBox->value()) != x_ || 
                static_cast<double>(ySpinBox->value()) != y_) {
                before = this->clone();
            }
            setContent(contentLineEdit->text());
            setPosition(
                static_cast<double>(xSpinBox->value()),
                static_cast<double>(ySpinBox->value())
            );
            std::shared_ptr<GraphicObject> after = this->clone();
            emit dialog->objectUpdated(before, after);
        });
    dialog->setLayout(layout);
}

std::shared_ptr<GraphicObject> Text::clone() const {
    return std::make_shared<Text>(*this);
}

void Text::copyFrom(const GraphicObject& other) {
    const Text& otherText = dynamic_cast<const Text&>(other);
    setContent(otherText.content_);
    setPosition(otherText.x_, otherText.y_);
    setSize(otherText.fontsize_);
    setStyle(otherText.fontfamily_);
    setBrushColor(other.brushColor());
    setFillColor(other.fillColor());
    setBrushWidth(other.brushWidth());
}

void Text::setnewPos(double x, double y){
    x_ = x;
    y_ = y;
}

void Text::setendPos(double x, double y){
    return;
}

