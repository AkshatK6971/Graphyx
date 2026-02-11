#include "MainWindow.hpp"
#include <QMenuBar>
#include <QToolBar>
#include <QFileDialog>
#include <QFontDatabase>
#include <QColorDialog>
#include <QMessageBox>
#include <QApplication>
#include <QInputDialog>
#include <QCloseEvent>
#include "../parser/SvgParser.hpp"
#include "../parser/SvgWriter.hpp"
#include "../commands/AddObjectCommand.hpp"
#include "../commands/DeleteObjectCommand.hpp"
#include "../commands/PropertyChangeCommand.hpp"
#include "../models/Text.hpp"
using namespace std;

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("Micro Vector Editor");
    setWindowState(Qt::WindowMaximized);
    canvas = new Canvas(this);
    setCentralWidget(canvas);
    propertyPanel = new PropertyPanel(this);
    addDockWidget(Qt::RightDockWidgetArea, propertyPanel);
    createMenus();
    createToolBars();
    newFile();

    connect(canvas, &Canvas::objectSelected, this, [this](GraphicObject* object) {
        propertyPanel->setObject(object);
        syncToolBar(object);
        onToolChange(Tool::Select);
        if(auto obj = dynamic_cast<Text*>(object))
        {
            fontFamilyLabel->setEnabled(true);
            fontFamilyComboBox->setEnabled(true);
            fontSizeLabel->setEnabled(true);
            fontSizeSpinBox->setEnabled(true);
            fontFamilyComboBox->blockSignals(true);
            fontFamilyComboBox->setCurrentText(QString::fromStdString(obj->getFontFamily()));
            fontFamilyComboBox->blockSignals(false);
            fontSizeSpinBox->blockSignals(true);
            fontSizeSpinBox->setValue(obj->getFontSize());
            fontSizeSpinBox->blockSignals(false);
        }
    });
    connect(canvas, &Canvas::selectionCleared, this, [this]() {
        propertyPanel->clear();
        onToolChange(Tool::Select);
    });
    connect(canvas, &Canvas::canvasResized, this, [this](){
        double width = canvas->width();
        double height = canvas->height();
        propertyPanel->setMaxDimensions(width, height);
        diagram->setWidth(width);
        diagram->setHeight(height);
    });

    connect(canvas, &Canvas::objectCreated, this, [this](shared_ptr<GraphicObject> obj){
        undoRedoStack->execute(make_unique<AddObjectCommand>(diagram, obj));
        isModified = true;
    });
    connect(canvas, &Canvas::objectDeleted, this, [this](shared_ptr<GraphicObject> obj){
        undoRedoStack->execute(make_unique<DeleteObjectCommand>(diagram, obj));
        isModified = true;
    });
    connect(propertyPanel, &PropertyPanel::objectModified, this, [this](function<void()> oldState, function<void()> newState, string description){
        undoRedoStack->execute(make_unique<PropertyChangeCommand>(oldState, newState, description));
        isModified = true;
        canvas->update();
    });
    connect(canvas, &Canvas::objectModified, this, [this](function<void()> oldState, function<void()> newState, string description){
        undoRedoStack->execute(make_unique<PropertyChangeCommand>(oldState, newState, description));
        isModified = true;
        canvas->update();
    });
    connect(canvas, &Canvas::toolChanged, this, &MainWindow::onToolChange);
    connect(canvas, &Canvas::requestTextInput, this, [this](double x, double y){
        bool ok;
        QString text = QInputDialog::getText(this, "Insert Text", "Enter text:", QLineEdit::Normal, "", &ok);
        if (ok)
        canvas->commitText(x, y, text);
    });
}

MainWindow::~MainWindow() = default;

void MainWindow::newFile()
{
    if (!modifySave())
    return;

    diagram = make_shared<Diagram>(canvas->height(), canvas->width());
    currentFileName.clear();
    undoRedoStack = make_shared<UndoRedoStack>();
    canvas->setDiagram(diagram.get());
    canvas->clearCopiedObject();
    canvas->update();
    isModified = false;
}

void MainWindow::openFile()
{
    if (!modifySave())
    return;

    QString fileName = QFileDialog::getOpenFileName(this, "Open SVG File", "", "SVG Files (*.svg)");
    if(!fileName.isEmpty())
    {
        SvgParser parser;
        diagram = parser.parseFile(fileName.toStdString());
        canvas->setDiagram(diagram.get());
        canvas->clearCopiedObject();
        currentFileName = fileName;
        isModified = false;
    }
}

void MainWindow::saveFile()
{
    if(currentFileName.isEmpty())
    {
        saveFileAs();
        return;
    }
    SvgWriter writer;
    writer.writeFile(diagram, currentFileName.toStdString());
    isModified = false;
}

void MainWindow::saveFileAs()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Save SVG File As", "", "SVG Files (*.svg)");
    if(fileName.isEmpty()) return;

    currentFileName = fileName;
    saveFile();
}

bool MainWindow::modifySave()
{
    if (!isModified)
        return true;

    QMessageBox::StandardButton ret = QMessageBox::warning(this,
            "Unsaved Changes",
            "The document has been modified.\n"
            "Do you want to save your changes?",
            QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel
        );

    if (ret == QMessageBox::Save)
    {
        saveFile();
        return true;
    }
    else if (ret == QMessageBox::Discard)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (modifySave())
        event->accept();
    else
        event->ignore();
}

QIcon MainWindow::makeColorIcon(const QColor &color)
{
    QPixmap pix(24, 24);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setPen(Qt::black);
    p.setBrush(color);
    p.drawRect(0, 0, 23, 23);
    return QIcon(pix);
}

void MainWindow::createMenus()
{
    QMenu *fileMenu = menuBar()->addMenu("&File");
    QAction *newAction = fileMenu->addAction("New");
    QAction *openAction = fileMenu->addAction("Open");
    QAction *saveAction = fileMenu->addAction("Save");
    QAction *saveAsAction = fileMenu->addAction("Save As");
    QAction *closeAction = fileMenu->addAction("Close");

    newAction->setShortcut(QKeySequence::New);
    openAction->setShortcut(QKeySequence::Open);
    saveAction->setShortcut(QKeySequence::Save);
    saveAsAction->setShortcut(QKeySequence::SaveAs);
    closeAction->setShortcut(QKeySequence::Close);

    connect(newAction, &QAction::triggered, this, &MainWindow::newFile);
    connect(openAction, &QAction::triggered, this, &MainWindow::openFile);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveFile);
    connect(saveAsAction, &QAction::triggered, this, &MainWindow::saveFileAs);
    connect(closeAction, &QAction::triggered, this, &MainWindow::close);

    QMenu *editMenu = menuBar()->addMenu("&Edit");
    QAction *cutAction = editMenu->addAction("Cut");
    QAction *copyAction = editMenu->addAction("Copy");
    QAction *pasteAction = editMenu->addAction("Paste");
    QAction *undoAction = editMenu->addAction("Undo");
    QAction *redoAction = editMenu->addAction("Redo");

    undoAction->setShortcut(QKeySequence::Undo);
    redoAction->setShortcut(QKeySequence::Redo);
    cutAction->setShortcut(QKeySequence::Cut);
    copyAction->setShortcut(QKeySequence::Copy);
    pasteAction->setShortcut(QKeySequence::Paste);

    connect(undoAction, &QAction::triggered, this, [this]() {
        undoRedoStack->undo();
        canvas->update();
    });
    connect(redoAction, &QAction::triggered, this, [this]() {
        undoRedoStack->redo();
        canvas->update();
    });
    connect(cutAction, &QAction::triggered, canvas, &Canvas::cutEvent);
    connect(copyAction, &QAction::triggered, canvas, &Canvas::copyEvent);
    connect(pasteAction, &QAction::triggered, canvas, [this]() {
        canvas->pasteEvent(QPointF(canvas->width() / 2, canvas->height() / 2));
    });

    QMenu *viewMenu = menuBar()->addMenu("&View");
    QAction *propertyPanelAction = viewMenu->addAction("View Property Panel");
    propertyPanelAction->setCheckable(true);
    propertyPanelAction->setChecked(true);
    connect(propertyPanelAction, &QAction::triggered, this, [this](bool checked){propertyPanel->setVisible(checked);});

    QMenu *helpMenu = menuBar()->addMenu("&Help");
    QAction *aboutAction = helpMenu->addAction("About");
    connect(aboutAction, &QAction::triggered, this, [](){
        QMessageBox::about(nullptr, "About Micro Vector Editor",
                           "Micro Vector Editor\n"
                           "A simple vector graphics editor built with Qt.\n"
                           "2026 @ Akshat Khandelwal");
    });
}

void MainWindow::createToolBars()
{
    QToolBar *toolBar = addToolBar("Tools");
    QAction *selectTool = toolBar->addAction("Select");
    QAction *lineTool = toolBar->addAction("Line");
    QAction *rectangleTool = toolBar->addAction("Rectangle");
    QAction *circleTool = toolBar->addAction("Circle");
    QAction *polygonTool = toolBar->addAction("Polygon");
    QAction *freehandTool = toolBar->addAction("Freehand");
    QAction *textTool = toolBar->addAction("Text");
    QAction *eraserTool = toolBar->addAction("Eraser");

    selectTool->setIcon(QIcon(":/icons/images/select.svg"));
    rectangleTool->setIcon(QIcon(":/icons/images/rectangle.svg"));
    circleTool->setIcon(QIcon(":/icons/images/circle.svg"));
    lineTool->setIcon(QIcon(":/icons/images/line.svg"));
    textTool->setIcon(QIcon(":/icons/images/text.svg"));
    eraserTool->setIcon(QIcon(":/icons/images/eraser.svg"));
    polygonTool->setIcon(QIcon(":/icons/images/polygon.svg"));
    freehandTool->setIcon(QIcon(":/icons/images/freehand.svg"));

    connect(selectTool, &QAction::triggered, this, [this]() { canvas->setTool(Tool::Select); });
    connect(lineTool, &QAction::triggered, this, [this]() { canvas->setTool(Tool::Line); });
    connect(rectangleTool, &QAction::triggered, this, [this]() { canvas->setTool(Tool::Rectangle); });
    connect(circleTool, &QAction::triggered, this, [this]() { canvas->setTool(Tool::Circle); });
    connect(polygonTool, &QAction::triggered, this, [this]() { canvas->setTool(Tool::Polygon); });
    connect(freehandTool, &QAction::triggered, this, [this]() { canvas->setTool(Tool::FreeHand); });
    connect(textTool, &QAction::triggered, this, [this]() { canvas->setTool(Tool::Text); });
    connect(eraserTool, &QAction::triggered, this, [this]() { canvas->setTool(Tool::Eraser); });

    toolBar->addSeparator();
    QLabel *currentColor = new QLabel("Fill Color:");
    fillColorAction = new QAction(this);
    fillColorAction->setToolTip("Fill Color");
    fillColorAction->setIcon(makeColorIcon(QColor(currentFillColor)));
    connect(fillColorAction, &QAction::triggered, this, [this]() {
        QColor color = QColorDialog::getColor(currentFillColor, this, "Select Fill Color");
        if(color.isValid())
        {
            currentFillColor = color;
            fillColorAction->setIcon(makeColorIcon(color));
            canvas->setSelectedFillColor(color);
        }
    });
    toolBar->addWidget(currentColor);
    toolBar->addAction(fillColorAction);

    toolBar->addSeparator();
    QLabel *strokeColorLabel = new QLabel("Stroke Color:");
    strokeColorAction = new QAction(this);
    strokeColorAction->setToolTip("Stroke Color");
    strokeColorAction->setIcon(makeColorIcon(QColor(currentStrokeColor)));
    connect(strokeColorAction, &QAction::triggered, this, [this]() {
        QColor color = QColorDialog::getColor(currentStrokeColor, this, "Select Stroke Color");
        if(color.isValid())
        {
            currentStrokeColor = color;
            strokeColorAction->setIcon(makeColorIcon(color));
            canvas->setSelectedStrokeColor(color);
        }
    });
    toolBar->addWidget(strokeColorLabel);
    toolBar->addAction(strokeColorAction);

    toolBar->addSeparator();
    QLabel *strokeWidthLabel = new QLabel("Stroke Width:");
    strokeWidthSpinBox = new QSpinBox();
    strokeWidthSpinBox->setRange(1, 10);
    strokeWidthSpinBox->setValue(currentStrokeWidth);
    strokeWidthSpinBox->setToolTip("Stroke Width");
    connect(strokeWidthSpinBox, &QSpinBox::valueChanged, this, [this](int value){
        currentStrokeWidth = value;
        canvas->setSelectedStrokeWidth(value);
    });
    toolBar->addWidget(strokeWidthLabel);
    toolBar->addWidget(strokeWidthSpinBox);

    toolBar->addSeparator();
    fontFamilyLabel = new QLabel("Font Family:");
    fontFamilyComboBox = new QComboBox();
    fontFamilyComboBox->addItems(QFontDatabase().families());
    fontFamilyComboBox->setCurrentText("Arial");
    fontFamilyComboBox->setToolTip("Font Family");
    connect(fontFamilyComboBox, &QComboBox::currentTextChanged, this, [this](const QString &fontFamily){canvas->setSelectedFontFamily(fontFamily);});
    toolBar->addWidget(fontFamilyLabel);
    toolBar->addWidget(fontFamilyComboBox);
    fontFamilyLabel->setEnabled(false);
    fontFamilyComboBox->setEnabled(false);

    toolBar->addSeparator();
    fontSizeLabel = new QLabel("Font Size:");
    fontSizeSpinBox = new QSpinBox();
    fontSizeSpinBox->setRange(6, 72);
    fontSizeSpinBox->setValue(12);
    fontSizeSpinBox->setToolTip("Font Size");
    connect(fontSizeSpinBox, &QSpinBox::valueChanged, this, [this](int size){canvas->setSelectedFontSize(size);});
    toolBar->addWidget(fontSizeLabel);
    toolBar->addWidget(fontSizeSpinBox);
    fontSizeLabel->setEnabled(false);
    fontSizeSpinBox->setEnabled(false);

    toolBar->addSeparator();
    polygonSideLabel = new QLabel("Polygon Sides:");
    polygonSideSpinBox = new QSpinBox();
    polygonSideSpinBox->setRange(3, 12);
    polygonSideSpinBox->setValue(3);
    polygonSideSpinBox->setToolTip("Polygon Sides");
    connect(polygonSideSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int sides){canvas->setPolygonSides(sides);});
    toolBar->addWidget(polygonSideLabel);
    toolBar->addWidget(polygonSideSpinBox);
    polygonSideLabel->setEnabled(false);
    polygonSideSpinBox->setEnabled(false);
}

void MainWindow::syncToolBar(GraphicObject* obj)
{
    if (!obj) return;

    currentFillColor = QColor(QString::fromStdString(obj->getFillColor()));
    currentStrokeColor = QColor(QString::fromStdString(obj->getStrokeColor()));
    currentStrokeWidth = obj->getStrokeWidth();

    fillColorAction->setIcon(makeColorIcon(currentFillColor));
    strokeColorAction->setIcon(makeColorIcon(currentStrokeColor));
    strokeWidthSpinBox->blockSignals(true);
    strokeWidthSpinBox->setValue(currentStrokeWidth);
    strokeWidthSpinBox->blockSignals(false);

    canvas->setSelectedFillColor(currentFillColor);
    canvas->setSelectedStrokeColor(currentStrokeColor);
    canvas->setSelectedStrokeWidth(currentStrokeWidth);
}

void MainWindow::onToolChange(Tool tool)
{
    polygonSideLabel->setEnabled(false);
    polygonSideSpinBox->setEnabled(false);
    fontFamilyLabel->setEnabled(false);
    fontSizeLabel->setEnabled(false);
    fontSizeSpinBox->setEnabled(false);
    fontFamilyComboBox->setEnabled(false);

    if(tool == Tool::Polygon)
    {
        polygonSideLabel->setEnabled(true);
        polygonSideSpinBox->setEnabled(true);
    }
    else if(tool == Tool::Text)
    {
        fontFamilyLabel->setEnabled(true);
        fontSizeLabel->setEnabled(true);
        fontSizeSpinBox->setEnabled(true);
        fontFamilyComboBox->setEnabled(true);
    }
}