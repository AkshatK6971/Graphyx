#pragma once
#include "../models/Diagram.hpp"
#include "../models/FreeHand.hpp"
#include <QWidget>

enum class Tool
{
    Select,
    Line,
    Circle,
    Rectangle,
    Polygon,
    FreeHand,
    Text,
    Eraser
};

class Canvas: public QWidget
{
    Q_OBJECT

    private:
    Diagram *diagram;
    bool isDrawing = false;
    QPointF startPos;
    QPointF currentPos;
    std::weak_ptr<GraphicObject> selectedObject;
    std::shared_ptr<GraphicObject> copiedObject;
    QContextMenuEvent* contextMenuEventPtr;
    Tool currentTool = Tool::Select;
    int strokeWidth = 1;
    QColor strokeColor = "black";
    QColor fillColor = "white";
    int polygonSides = 3;
    QString fontFamily = "Arial";
    int fontSize = 12;
    bool syncingSelection = false;
    std::vector<QPointF> freeHandPoints;

    public:
    Canvas(QWidget *parent = nullptr);
    ~Canvas();
    void setDiagram(Diagram* diagram);
    void setTool(Tool tool);
    void setPolygonSides(int sides);
    void copyEvent();
    void pasteEvent(QPointF pos);
    void cutEvent();
    void clearCopiedObject();
    QMenu* createContextMenu(QPointF pos);
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    std::vector<CubicBezier> fitBeziersToPoints(std::vector<QPointF>& points);

    signals:
    void objectSelected(GraphicObject* object);
    void selectionCleared();
    void canvasResized();
    void objectCreated(std::shared_ptr<GraphicObject> obj);
    void objectDeleted(std::shared_ptr<GraphicObject> obj);
    void objectModified(std::function<void()> oldState, std::function<void()> newState, std::string description);
    void requestTextInput(double x, double y);
    void toolChanged(Tool tool);

    public slots:
    void setSelectedFillColor(const QColor& color);
    void setSelectedStrokeColor(const QColor& color);
    void setSelectedStrokeWidth(int width);
    void setSelectedFontFamily(const QString& fontFamily);
    void setSelectedFontSize(int fontSize);
    void commitText(double x, double y, const QString& text);
};