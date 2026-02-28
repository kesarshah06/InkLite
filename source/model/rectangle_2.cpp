#include "rectangle.h"

void Rectangle::populatePropertyDialog(PropertyDialog* dialog) {
    QLayout* layout = dialog->layout();

    QLabel* lxLabel = new QLabel("Top-Left X:", dialog);
    QSpinBox* lxSpinBox = new QSpinBox(dialog);
    lxSpinBox->setRange(-10000, 10000);
    lxSpinBox->setValue(static_cast<int>(lx_));
    layout->addWidget(lxLabel);
    layout->addWidget(lxSpinBox);

    QLabel* lyLabel = new QLabel("Top-Left Y:", dialog);
    QSpinBox* lySpinBox = new QSpinBox(dialog);
    lySpinBox->setRange(-10000, 10000);
    lySpinBox->setValue(static_cast<int>(ly_));
    layout->addWidget(lyLabel);
    layout->addWidget(lySpinBox);

    QLabel* widthLabel = new QLabel("Width:", dialog);
    QSpinBox* widthSpinBox = new QSpinBox(dialog);
    widthSpinBox->setRange(1, 10000);
    widthSpinBox->setValue(static_cast<int>(width_));
    layout->addWidget(widthLabel);
    layout->addWidget(widthSpinBox);

    QLabel* heightLabel = new QLabel("Height:", dialog);
    QSpinBox* heightSpinBox = new QSpinBox(dialog);
    heightSpinBox->setRange(1, 10000);
    heightSpinBox->setValue(static_cast<int>(height_));
    layout->addWidget(heightLabel);
    layout->addWidget(heightSpinBox);

    QLabel* rxLabel = new QLabel("Corner Radius X:", dialog);
    QSpinBox* rxSpinBox = new QSpinBox(dialog);
    rxSpinBox->setRange(0, 1000);
    rxSpinBox->setValue(static_cast<int>(rx_));
    layout->addWidget(rxLabel);
    layout->addWidget(rxSpinBox);

    QLabel* ryLabel = new QLabel("Corner Radius Y:", dialog);
    QSpinBox* rySpinBox = new QSpinBox(dialog);
    rySpinBox->setRange(0, 1000);
    rySpinBox->setValue(static_cast<int>(ry_));
    layout->addWidget(ryLabel);
    layout->addWidget(rySpinBox);

    auto* okButton = new QPushButton("OK", dialog);
    layout->addWidget(okButton);

    auto* cancelButton = new QPushButton("Cancel", dialog);
    layout->addWidget(cancelButton);

    QObject::connect(cancelButton, &QPushButton::clicked,
        [dialog]() {
            dialog->close();
        });

    QObject::connect(okButton, &QPushButton::clicked,
    [this, dialog, lxSpinBox, lySpinBox, widthSpinBox, heightSpinBox, rxSpinBox, rySpinBox]() {
        std::shared_ptr<GraphicObject> before = nullptr;
        if(lxSpinBox->value() != lx_ || lySpinBox->value() != ly_ ||
            widthSpinBox->value() != width_ || heightSpinBox->value() != height_ ||
            rxSpinBox->value() != rx_ || rySpinBox->value() != ry_) {
            before = this->clone();
        }
        setTopLeft(
            lxSpinBox->value(),
            lySpinBox->value()
        );
        setDimensions(
            widthSpinBox->value(),
            heightSpinBox->value()
        );
        setRadius(
            rxSpinBox->value(),
            rySpinBox->value()
        );
        std::shared_ptr<GraphicObject> after = this->clone();
        emit dialog->objectUpdated(before, after);
    });
    dialog->setLayout(layout);
}

QPointF Rectangle::boundingBox() const {
    return QPointF(lx_-2 + width_ + 4, ly_-2 + height_ + 4);
}