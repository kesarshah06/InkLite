#include "main_window.h"

void MainWindow::setupToolBar2() {

    // the second toolbar contains the text tool and font properties,
    // which are added using the same approach as the first toolbar
    QToolBar* textBar = new QToolBar("Fonts", this);

    addToolBar(Qt::TopToolBarArea, textBar);

    // the icons for the text tool and font properties are stored in the 
    //resources.qrc file, which is compiled into the application
    textBar->setMovable(true);
    textBar->setToolButtonStyle(Qt::ToolButtonFollowStyle);
    auto* textAction = textBar->addAction(QIcon(":/icons/text.svg"), "");

    // connecting the text tool action to a lambda function that sets 
    //the current tool in canvas to text tool
    textAction->setToolTip("Text Tool");
    connect(textAction, &QAction::triggered, this, [this]() {canvas->setCurrentTool(Canvas::Tool::Text);});
    auto* fontFamily = new QFontComboBox(this);

    // setting the current font in the font family combo box to 
    // Arial, which is the default font in canvas
    fontFamily->setCurrentFont(QFont("Arial"));
    textBar->addWidget(fontFamily);
    connect(fontFamily, &QFontComboBox::currentFontChanged,this, [this](const QFont& font){canvas->setFontFamily(font.family());});
    auto* fontSizeLabel = textBar->addAction(QIcon(":/icons/font_size.svg"), "");

    fontSizeLabel->setToolTip("Font Size");
    auto* fontSize = new QSpinBox(this);

    // setting the range of the font size spin box to 6-72, 
    //which is a common range for font sizes, and setting the default value to 12, 
    //which is the default font size in canvas
    fontSize->setRange(6, 72);
    fontSize->setValue(12);
    fontSize->setFixedWidth(60);
    textBar->addWidget(fontSize);
    connect(fontSize, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int size) { canvas->setFontSize(size);});

    connect(canvas, &Canvas::takeTextInput,this, [this]() {
        bool ok;
        QString text = QInputDialog::getText( this,"Text Input", "Enter text:",QLineEdit::Normal,"",&ok);
        if (ok && !text.isEmpty()) {canvas->setTextString(text);}});

}