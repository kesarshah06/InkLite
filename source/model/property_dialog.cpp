#include "property_dialog.h"
#include "graphic_object.h"

PropertyDialog::PropertyDialog(QWidget* parent)
    : QDialog(parent),
      layout_(new QVBoxLayout(this)) {

    setWindowTitle("Properties");
    setWindowFlags(windowFlags() | Qt::Tool);
    setModal(false);
}

void PropertyDialog::clear() {
    while (QLayoutItem* item = layout_->takeAt(0)) {
        delete item->widget();
        delete item;
    }
}

void PropertyDialog::setObject(std::shared_ptr<GraphicObject> obj) {
    clear();
    object_ = obj;

    if (!object_) return;

    object_->populatePropertyDialog(this);

    show();
    raise();
}
