#pragma once
#include <QDialog>
#include <QVBoxLayout>
#include <memory>

class GraphicObject;

class PropertyDialog : public QDialog {
    Q_OBJECT
public:
    explicit PropertyDialog(QWidget* parent = nullptr);

    void setObject(std::shared_ptr<GraphicObject> obj);
    void clear();

signals:
    void objectUpdated(
        std::shared_ptr<GraphicObject> before,
        std::shared_ptr<GraphicObject> after
    );

private:
    QVBoxLayout* layout_;
    std::shared_ptr<GraphicObject> object_;
};
