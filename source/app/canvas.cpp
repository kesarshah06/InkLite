#include "canvas.h"

Canvas::Canvas(QWidget* parent)
    : QWidget(parent) {
    setMinimumSize(800, 600);
    setFocusPolicy(Qt::StrongFocus);

}
