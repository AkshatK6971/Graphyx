#pragma once
#include "../commands/UndoRedoStack.hpp"
#include "../models/Diagram.hpp"
#include "PropertyPanel.hpp"
#include "Canvas.hpp"
#include <QString>
#include <QWidget>
#include <QSpinBox>
#include <QMainWindow>
#include <QComboBox>
#include <QLabel>

class MainWindow : public QMainWindow
{
    Q_OBJECT

    private:
    Canvas *canvas;
    PropertyPanel *propertyPanel;
    std::shared_ptr<Diagram> diagram;
    std::shared_ptr<UndoRedoStack> undoRedoStack;
    QString currentFileName;
    QColor currentFillColor = "white";
    QColor currentStrokeColor = "black";
    int currentStrokeWidth = 1;
    bool isModified = false;
    QAction* fillColorAction = nullptr;
    QAction* strokeColorAction = nullptr;
    QSpinBox* strokeWidthSpinBox = nullptr;
    QSpinBox* polygonSideSpinBox = nullptr;
    QLabel* polygonSideLabel = nullptr;
    QLabel* fontFamilyLabel = nullptr;
    QComboBox* fontFamilyComboBox = nullptr;
    QLabel* fontSizeLabel = nullptr;
    QSpinBox* fontSizeSpinBox = nullptr;

    public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void openFile();
    void saveFile();
    void saveFileAs();
    void newFile();
    bool modifySave();
    void closeEvent(QCloseEvent *event) override;
    void createMenus();
    void createToolBars();
    QIcon makeColorIcon(const QColor &color);
    void syncToolBar(GraphicObject* obj);
    void onToolChange(Tool tool);
    void onTextInputRequested(double x, double y);
};