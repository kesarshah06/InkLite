#pragma once
#include <vector>
#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QKeyEvent>
#include "model/diagram.h"
#include "model/graphic_object.h"
#include "model/circle.h"
#include "model/rectangle.h"
#include "model/hexagon.h"
#include "model/line.h"
#include "model/polyline.h"
#include "model/text.h"
#include "model/polygon.h"
#include <cmath>
#include <stack>
#include "model/diagram.h"

// a representation of an action performed on the canvas, which can be used for undo and redo functionality.
struct Action{
    enum class Type {
        Add,
        Modify,
        Remove
    } ;
    Type type;
    std::shared_ptr<GraphicObject> object;
    std::shared_ptr<GraphicObject> after;
    std::shared_ptr<GraphicObject> before;
};

class Canvas : public QWidget {
    Q_OBJECT

public:

    enum class Tool {
        Select,
        Circle,
        Rect,
        Hexagon,
        Line,
        Polyline,
        Text,
        Eraser,
        Freehand,
        Selection
    };

    enum class Mode {
        Cut,
        Copy,
        Move,
        Resize,
        Nothing
    };

    explicit Canvas(QWidget* parent = nullptr);

    void setDiagram(std::shared_ptr<Diagram> diagram);
    void setStrokeColor(QColor strokeColor);
    void setFillColor(QColor fillColor);
    void setStrokeWidth(int strokeWidth);
    void setFontFamily(const QString& fontFamily);
    void setFontSize(int fontSize);
    void setTextString(const QString& textString);
    void setSelectedObject(std::shared_ptr<GraphicObject> obj);
    void setCurrentMode(Mode mode);
    void clearCanvas();
    void setMoveObject(std::shared_ptr<GraphicObject> obj);
    //void setPasteR(int r);

    QColor strokeColor() const;
    QColor fillColor() const;
    int strokeWidth() const;
    QString fontFamily() const;
    int fontSize() const;
    QString textString() const;
    std::shared_ptr<GraphicObject> selectedObject() const;
    std::shared_ptr<Diagram> diagram();
    Canvas::Mode currentMode() const;
    std::shared_ptr<GraphicObject> moveObject() const;
    //int pasteR() const;

    void setCurrentTool(Tool tool);

    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

    void escapePolylineDrawing(QKeyEvent* event);
    void enterPolylineDrawing(QKeyEvent* event);

    void keyPressEvent(QKeyEvent* event) override;

    void undoAct();
    void redoAct();
    void copyAct();
    void cutAct();
    void addUndo(int x, std::shared_ptr<GraphicObject> obj, std::shared_ptr<GraphicObject> before, std::shared_ptr<GraphicObject> after);
    void applyAction(const Action& action, bool undoing);

private:
    std::shared_ptr<Diagram> diagram_ = nullptr;
    Tool currentTool_ = Tool::Select;
    bool drawing_ = false;
    QPointF start_;
    QPointF current_;
    QColor strokeColor_ = Qt::black;
    QColor fillColor_ = Qt::white;
    int strokeWidth_ = 1;
    QString fontFamily_ = "Arial";
    int fontSize_ = 12;
    QString textString_ = "";
    std::vector<QPointF> polylinePoints_;
    std::shared_ptr<GraphicObject> selectedObject_ = nullptr;
    std::stack<Action> undo;
    std::stack<Action> redo;
    Mode currentMode_ = Mode::Nothing;
    std::shared_ptr<GraphicObject> moveObj_ = nullptr;
    //int pasteR_ = 0;

signals:
    void shapeAdded();
    void takeTextInput();
    void shapeSelected();
};
