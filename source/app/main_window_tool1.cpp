#include "main_window.h"

// this file contains all the functions related to the tool bar, which are used to set the current tool in canvas and to set the stroke color, fill color and stroke width in canvas
void MainWindow::setupToolBar1() {
    // Tool Bar
    QToolBar* toolBar = new QToolBar("Tools", this);
    addToolBar(Qt::TopToolBarArea, toolBar);
    toolBar->setIconSize(QSize(36, 36));
    toolBar->setToolButtonStyle(Qt::ToolButtonFollowStyle);
    toolBar->setMovable(true);

    // adding actions for each shape tool, which set the current tool in canvas when triggered
    // the icons for the tools are stored in the resources.qrc file, which is compiled into the application
    auto* circleAction = toolBar->addAction(QIcon(":/icons/circle.svg"), "");
    circleAction->setToolTip("Circle");
    auto* rectAction = toolBar->addAction(QIcon(":/icons/rectangle.svg"), "");
    rectAction->setToolTip("Rectangle");
    auto* hexaAction = toolBar->addAction(QIcon(":/icons/hexagon.svg"), "");
    hexaAction->setToolTip("Hexagon");
    auto* lineAction = toolBar->addAction(QIcon(":/icons/line.svg"), "");
    lineAction->setToolTip("Line");
    auto* polyAction = toolBar->addAction(QIcon(":/icons/polyline.svg"), "");
    polyAction->setToolTip("Polygon");
    auto* freeAction = toolBar->addAction(QIcon(":/icons/freehand.svg"), "");
    freeAction->setToolTip("Freehand");

    // connecting the actions to the corresponding slots in main window, which set the current tool in canvas
    connect(circleAction, &QAction::triggered, this, &MainWindow::addCircle);
    connect(rectAction, &QAction::triggered, this, &MainWindow::addRect);
    connect(hexaAction, &QAction::triggered, this, &MainWindow::addHex);
    connect(lineAction, &QAction::triggered, this, &MainWindow::addLine);
    connect(polyAction, &QAction::triggered, this, &MainWindow::addPoly);
    connect(freeAction, &QAction::triggered, this, &MainWindow::addFreehand);

    // seperator between shape tools and select/eraser tools
    toolBar->addSeparator();

    // adding actions for select and eraser tools, which set the current tool in canvas when triggered
    auto* selectAction = toolBar->addAction(QIcon(":/icons/select.svg"), "");
    selectAction->setToolTip("Select Tool");
    connect(selectAction, &QAction::triggered, this, [this]() { 
        canvas->setCurrentTool(Canvas::Tool::Selection);});

    auto* eraseAction = toolBar->addAction(QIcon(":/icons/eraser.png"), "");    
    eraseAction->setToolTip("Eraser Tool");
    connect(eraseAction, &QAction::triggered, this, [this]() { 
        canvas->setCurrentTool(Canvas::Tool::Eraser);});

    // seperator between select/eraser tools and color/width tools
    toolBar->addSeparator();
    
    // stroke color, fill color and stroke width widgets are added to the toolbar 
    //using QWidgetAction, which allows us to add custom widgets to the toolbar
    auto* strokeWidget = new QWidget();
    auto* strokeLayout = new QHBoxLayout(strokeWidget);
    strokeLayout->setContentsMargins(4,4,4,4);
    auto* strokeIcon = new QToolButton();
    strokeIcon->setIcon(QIcon(":/icons/brush.png"));
    strokeIcon->setIconSize(QSize(28, 28));   // the icons for the stroke and fill color widgets are stored in the resources.qrc file, which is compiled into the application 
    strokeIcon->setFixedSize(32, 32);   // the stroke and fill color widgets are created using the createColorPreview function, which creates a QToolButton with a colored background that shows the current color and opens a QColorDialog when clicked       
    strokeIcon->setAutoRaise(true);          
    strokeIcon->setEnabled(false);   
    auto* strokePreview = createColorPreview(canvas->strokeColor(), 
                    "Stroke Color",[this](const QColor& c) {canvas->setStrokeColor(c);});

    // the stroke color widget is added to the toolbar using 
    // QWidgetAction, which allows us to add custom widgets to the toolbar
    strokeLayout->addWidget(strokeIcon);
    strokeLayout->addWidget(strokePreview);

    // the stroke color widget is added to the toolbar using QWidgetAction, 
    //which allows us to add custom widgets to the toolbar
    auto* strokeAction = new QWidgetAction(this);
    strokeAction->setDefaultWidget(strokeWidget);
    toolBar->addAction(strokeAction);
    strokeAction->setToolTip("Stroke Color");
    QSpinBox* widthSpin = new QSpinBox(this);
    widthSpin->setRange(1, 20);
    widthSpin->setValue(canvas->strokeWidth());
    widthSpin->setFixedWidth(60);
    connect(widthSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int w) {canvas->setStrokeWidth(w);});

    auto* widthLabel = toolBar->addAction(QIcon(":/icons/stroke.svg"), "");
    widthLabel->setToolTip("Brush Width");
    toolBar->addWidget(widthSpin);
    widthSpin->setToolTip("Stroke Width");
    toolBar->addSeparator();    
    auto* fillWidget = new QWidget();
    auto* fillLayout = new QHBoxLayout(fillWidget);
    fillLayout->setContentsMargins(4,4,4,4);
    auto* fillIcon = new QToolButton();
    fillIcon->setIcon(QIcon(":/icons/bucket.png"));
    fillIcon->setIconSize(QSize(28, 28));    
    fillIcon->setFixedSize(32, 32);         
    fillIcon->setAutoRaise(true);           
    fillIcon->setEnabled(false);   
    auto* fillPreview = createColorPreview(canvas->fillColor(), 
        "Fill Color",[this](const QColor& c) {canvas->setFillColor(c);});
    fillLayout->addWidget(fillIcon);
    fillLayout->addWidget(fillPreview);
    auto* fillAction = new QWidgetAction(this);
    fillAction->setDefaultWidget(fillWidget);
    toolBar->addAction(fillAction);
    fillAction->setToolTip("Fill Color");
    connect(canvas, &Canvas::shapeAdded, this, [this]() {isModified = true;});

    auto* undoAction = toolBar->addAction(QIcon(":/icons/undo.svg"), "");
    undoAction->setToolTip("Undo");

    auto* redoAction = toolBar->addAction(QIcon(":/icons/redo.svg"), "");
    redoAction->setToolTip("Redo");

    // connecting the undo and redo actions to the corresponding slots in canvas, 
    //which perform the undo and redo operations respectively
    connect(undoAction, &QAction::triggered, this, [this]() { 
        canvas->undoAct();});

    connect(redoAction, &QAction::triggered, this, [this]() { 
        canvas->redoAct();});

    // connecting the shapeSelected signal from canvas to a lambda function
    // that updates the stroke color, fill color and stroke width widgets in the toolbar to reflect the properties of the selected shape
    connect(canvas, &Canvas::shapeSelected, this, [this, fillPreview, strokePreview, widthSpin]() {
            if (!canvas->selectedObject()) return;
            fillPreview->setStyleSheet(QString("QToolButton { background:%1; border:1px solid black; }").arg(canvas->selectedObject()->fillColor().name()));
            strokePreview->setStyleSheet(QString("QToolButton { background:%1; border:1px solid black; }").arg(canvas->selectedObject()->brushColor().name()));
            widthSpin->setValue(canvas->selectedObject()->brushWidth());});
    propDialog_ = new PropertyDialog(this);

    toolBar->addSeparator();

    // adding actions for cut and copy tools, which set the current mode in canvas when triggered
    auto* cutAction = toolBar->addAction(QIcon(":/icons/cut.svg"), "");
    cutAction->setToolTip("Cut");
    connect(cutAction, &QAction::triggered, this, [this]() {
        canvas->setCurrentMode(Canvas::Mode::Cut);});

    auto* copyAction = toolBar->addAction(QIcon(":/icons/copy.svg"), "");
    copyAction->setToolTip("Copy");
    connect(copyAction, &QAction::triggered, this, [this]() {
        canvas->setCurrentMode(Canvas::Mode::Copy);});

    // connecting the shapeSelected signal from canvas to a lambda function
    // that updates the property dialog with the properties of the selected shape
    connect(canvas, &Canvas::shapeSelected, this, [this]() {
        auto obj = canvas->selectedObject();
        if (!obj) return;
        propDialog_->setObject(obj);
    });
    connect(propDialog_, &PropertyDialog::objectUpdated, this, [this](std::shared_ptr<GraphicObject> before, std::shared_ptr<GraphicObject> after){
        if(before){
            canvas->addUndo(1, canvas->selectedObject(), before, after);
            isModified = true;
            canvas->update();
        };
    }
    );
}