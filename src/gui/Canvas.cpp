#include "Canvas.hpp"
#include <QPainter>
#include <QPaintEvent>
#include <QMouseEvent>
#include <QDebug>
#include <QMenu>
#include "../models/GraphicObject.hpp"
#include "../models/Line.hpp"
#include "../models/Rectangle.hpp"
#include "../models/Circle.hpp"
#include "../models/Polygon.hpp"
#include "../models/Text.hpp"
using namespace std;

Canvas::Canvas(QWidget *parent) : QWidget(parent)
{
    setMinimumSize(400, 400);
    setAutoFillBackground(true);
    setFocusPolicy(Qt::StrongFocus);
}

Canvas::~Canvas() = default;

void Canvas::setDiagram(Diagram* diagram)
{
    this->diagram = diagram;
    isDrawing = false;
    selectedObject.reset();
    startPos = QPointF();
    currentPos = QPointF();

    update();
}

void Canvas::setTool(Tool tool)
{
    if(currentTool == tool) return;

    currentTool = tool;
    emit toolChanged(tool);
}

void Canvas::setPolygonSides(int sides)
{
    polygonSides = sides;
}

void Canvas::copyEvent()
{
    if(!diagram || selectedObject.expired()) return;
    auto obj = selectedObject.lock();

    copiedObject = obj->clone();
}

void Canvas::cutEvent()
{
    if(!diagram || selectedObject.expired()) return;
    auto obj = selectedObject.lock();

    copiedObject = obj->clone();
    emit objectDeleted(obj);
    selectedObject.reset();
    emit selectionCleared();
}

void Canvas::pasteEvent(QPointF pos)
{
    if(!diagram || !copiedObject) return;
    auto newObj = copiedObject->clone();

    if(auto obj = dynamic_cast<Line*>(newObj.get()))
    {
        QPointF offset(pos.x() - obj->getX1(), pos.y() - obj->getY1());
        obj->setX1(pos.x());
        obj->setY1(pos.y());
        obj->setX2(obj->getX2() + offset.x());
        obj->setY2(obj->getY2() + offset.y());
    }

    else if(auto obj = dynamic_cast<Rectangle*>(newObj.get()))
    {
        obj->setX(pos.x());
        obj->setY(pos.y());
    }

    else if(auto obj = dynamic_cast<Circle*>(newObj.get()))
    {
        obj->setX(pos.x());
        obj->setY(pos.y());
    }

    else if(auto obj = dynamic_cast<Polygon*>(newObj.get()))
    {
        QPointF offset(pos.x() - obj->centroid().x(), pos.y() - obj->centroid().y());
        auto points = obj->getPoints();
        for(int i = 0; i < points.size(); ++i)
        {
            points[i] = QPointF(points[i].x() + offset.x(), points[i].y() + offset.y());
        }
        obj->setPoints(points);
    }

    else if(auto obj = dynamic_cast<Text*>(newObj.get()))
    {
        QPointF offset(pos.x() - obj->getX(), pos.y() - obj->getY());
        obj->setX(pos.x());
        obj->setY(pos.y());
    }

    else if(auto obj = dynamic_cast<FreeHand*>(newObj.get()))
    {
        QPointF offset(pos.x() - obj->getTopLeft().x(), pos.y() - obj->getTopLeft().y());
        auto points = obj->getPoints();
        for (auto& b : points)
        {
            b.p0 += offset;
            b.c1 += offset;
            b.c2 += offset;
            b.p1 += offset;
        }
        obj->setPoints(points);
        obj->setTopLeft(pos);
    }

    emit objectCreated(newObj);
}

void Canvas::clearCopiedObject()
{
    copiedObject.reset();
}

QMenu* Canvas::createContextMenu(QPointF pos)
{
    QMenu *contextMenu = new QMenu(this);
    contextMenu->setContextMenuPolicy(Qt::CustomContextMenu);
    contextMenu->addAction("Cut", this, &Canvas::cutEvent);
    contextMenu->addAction("Copy", this, &Canvas::copyEvent);
    contextMenu->addAction("Paste", this, [this, pos]() {pasteEvent(pos);});
    return contextMenu;
}

void Canvas::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.fillRect(rect(), Qt::white);
    painter.setRenderHint(QPainter::Antialiasing, true);

    if(!diagram) return;
    for(const auto& obj : diagram->getObjects())
    {
        obj->draw(painter);
    }

    if(isDrawing)
    {
        painter.setPen(QPen(Qt::blue, 1, Qt::DashLine));
        painter.setBrush(Qt::NoBrush);
        switch(currentTool)
        {
            case Tool::Line:
                painter.drawLine(startPos, currentPos);
                break;

            case Tool::Rectangle:
            {
                int x = min(startPos.x(), currentPos.x());
                int y = min(startPos.y(), currentPos.y());
                int w = abs(currentPos.x() - startPos.x());
                int h = abs(currentPos.y() - startPos.y());
                painter.drawRect(x, y, w, h);
                break;
            }

            case Tool::Circle:
            {
                int x = (startPos.x() + currentPos.x()) / 2;
                int y = (startPos.y() + currentPos.y()) / 2;
                double radius = sqrt(pow(currentPos.x() - startPos.x(), 2) + pow(currentPos.y() - startPos.y(), 2)) / 2;
                painter.drawEllipse(QPointF(x, y), radius, radius);
                break;
            }

            case Tool::Polygon:
            {
                vector<QPointF> vertices;
                double cx = startPos.x();
                double cy = startPos.y();
                double dx = currentPos.x() - cx;
                double dy = currentPos.y() - cy;

                double radius = sqrt(dx*dx + dy*dy);
                double startAngle = atan2(dy, dx);
                double angleStep = 2 * M_PI / polygonSides;

                for (int i = 0; i < polygonSides; ++i)
                {
                    double angle = startAngle + i * angleStep;
                    double x = cx + radius * cos(angle);
                    double y = cy + radius * sin(angle);
                    vertices.emplace_back(QPointF(x, y));
                }
                painter.drawPolygon(vertices.data(), static_cast<int>(vertices.size()));
                break;
            }

            case Tool::FreeHand:
            {
                if(freeHandPoints.size() < 2) break;
                painter.drawPolyline(freeHandPoints.data(), freeHandPoints.size());
                break;
            }

            default:
            break;
        }
    }

    if(auto temp = selectedObject.lock())
    {
        painter.setPen(QPen(Qt::blue, 2, Qt::DashLine));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(temp->getBoundingBox());
    }
}

void Canvas::mousePressEvent(QMouseEvent *event)
{
    if(!diagram) return;
    if (event->button() == Qt::RightButton)
    {
        QMenu *contextMenu = createContextMenu(event->pos());
        contextMenu->exec(event->globalPosition().toPoint());
        contextMenu->deleteLater();
        return;
    }

    selectedObject.reset();
    auto& objects = diagram->getObjects();
    if(currentTool == Tool::Select)
    {
        for(auto it = objects.rbegin(); it != objects.rend(); ++it)
        {
            if((*it)->contains(event->pos()))
            {
                selectedObject = *it;
                break;
            }
        }

        if(auto temp = selectedObject.lock())
        {
            emit objectSelected(temp.get());
        }
        else
        {
            emit selectionCleared();
        }

        update();
        return;
    }

    else if(currentTool == Tool::Eraser)
    {
        for(auto it = objects.rbegin(); it != objects.rend(); ++it)
        {
            if((*it)->contains(event->pos()))
            {
                auto objToDelete = *it;
                emit objectDeleted(objToDelete);
                break;
            }
        }
        update();
        return;
    }

    else if (currentTool == Tool::Text)
    {
        double x = event->pos().x();
        double y = event->pos().y();
        emit requestTextInput(x, y);
        return;
    }

    else if(currentTool == Tool::FreeHand)
    {
        freeHandPoints.clear();
        freeHandPoints.push_back(event->pos());
    }

    startPos = event->pos();
    currentPos = startPos;
    isDrawing = true;
}

void Canvas::mouseMoveEvent(QMouseEvent *event)
{
    if(!diagram || !isDrawing) return;

    if(currentTool == Tool::FreeHand)
    {
        QPointF pos = event->pos();

        if(freeHandPoints.empty() || (pos - freeHandPoints.back()).manhattanLength() > 15)
        {
            freeHandPoints.push_back(pos);
        }
    }

    currentPos = event->pos();
    update();
}

void Canvas::mouseReleaseEvent(QMouseEvent *event)
{
    if(!diagram || !isDrawing) return;
    if (event->button() != Qt::LeftButton) return;

    isDrawing = false;
    currentPos = event->pos();
    double x1 = startPos.x();
    double y1 = startPos.y();
    double x2 = currentPos.x();
    double y2 = currentPos.y();

    switch(currentTool)
    {
        case Tool::Line:
        {
            emit objectCreated(make_shared<Line>(x1, y1, x2, y2, strokeWidth, strokeColor.name().toStdString(), fillColor.name().toStdString()));
            break;
        }

        case Tool::Rectangle:
        {
            emit objectCreated(make_shared<Rectangle>(min(x1, x2), min(y1, y2), abs(y2 - y1), abs(x2 - x1), 0, 0, strokeWidth, strokeColor.name().toStdString(), fillColor.name().toStdString()));
            break;
        }

        case Tool::Circle:
        {
            emit objectCreated(make_shared<Circle>((x1 + x2) / 2, (y1 + y2) / 2, sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2)) / 2, strokeWidth, strokeColor.name().toStdString(), fillColor.name().toStdString()));
            break;
        }

        case Tool::Polygon:
        {
            vector<QPointF> vertices;
            double cx = x1;
            double cy = y1;

            double dx = x2 - cx;
            double dy = y2 - cy;

            double radius = sqrt(dx*dx + dy*dy);
            double startAngle = atan2(dy, dx);
            double angleStep = 2 * M_PI / polygonSides;
            double sideLength = 2 * radius * sin(M_PI / polygonSides);

            for (int i = 0; i < polygonSides; ++i)
            {
                double angle = startAngle + i * angleStep;
                double x = cx + radius * cos(angle);
                double y = cy + radius * sin(angle);
                vertices.emplace_back(QPointF(x, y));
            }

            emit objectCreated(make_shared<Polygon>(polygonSides, sideLength, vertices, strokeWidth, strokeColor.name().toStdString(), fillColor.name().toStdString()));
            break;
        }

        case Tool::FreeHand:
        {
            auto beziers = fitBeziersToPoints(freeHandPoints);
            emit objectCreated(make_shared<FreeHand>(beziers, strokeWidth, strokeColor.name().toStdString(), fillColor.name().toStdString()));
            break;
        }

        default:
        break;
    }
    update();
}

void Canvas::resizeEvent(QResizeEvent *event)
{
    emit canvasResized();
}

vector<CubicBezier> Canvas::fitBeziersToPoints(vector<QPointF>& points)
{
    vector<CubicBezier> result;
    if (points.size() < 2) return result;

    points.insert(points.begin(), points.front());
    points.push_back(points.back());

    for (int i = 1; i + 2 < points.size(); ++i)
    {
        QPointF P0 = points[i - 1];
        QPointF P1 = points[i];
        QPointF P2 = points[i + 1];
        QPointF P3 = points[i + 2];

        CubicBezier cb;
        cb.p0 = P1;
        cb.p1 = P2;
        cb.c1 = P1 + (P2 - P0) / 6.0;
        cb.c2 = P2 - (P3 - P1) / 6.0;

        result.push_back(cb);
    }

    return result;
}

void Canvas::setSelectedFillColor(const QColor& color)
{
    fillColor = color;

    if (auto obj = selectedObject.lock())
    {
        string oldColor = obj->getFillColor();
        string newColor = color.name().toStdString();
        if(oldColor == newColor) return;
        emit objectModified(
            [obj, oldColor](){obj->setFillColor(oldColor);},
            [obj, newColor](){obj->setFillColor(newColor);},
            "changed fill color from " + oldColor + " to " + newColor);
        update();
    }
}

void Canvas::setSelectedStrokeColor(const QColor& color)
{
    strokeColor = color;

    if (auto obj = selectedObject.lock())
    {
        string oldColor = obj->getStrokeColor();
        string newColor = color.name().toStdString();
        if(oldColor == newColor) return;
        emit objectModified(
            [obj, oldColor](){obj->setStrokeColor(oldColor);},
            [obj, newColor](){obj->setStrokeColor(newColor);},
            "changed stroke color from " + oldColor + " to " + newColor);
        update();
    }
}

void Canvas::setSelectedStrokeWidth(int width)
{
    strokeWidth = width;

    if (auto obj = selectedObject.lock())
    {
        int oldWidth = obj->getStrokeWidth();
        int newWidth = width;
        if(oldWidth == newWidth) return;
        emit objectModified(
            [obj, oldWidth](){obj->setStrokeWidth(oldWidth);},
            [obj, newWidth](){obj->setStrokeWidth(newWidth);},
            "changed stroke width from " + to_string(oldWidth) + " to " + to_string(newWidth));
        update();
    }
}

void Canvas::setSelectedFontFamily(const QString& fontFamily)
{
    this->fontFamily = fontFamily;

    if (auto obj = selectedObject.lock())
    {
        auto textObj = dynamic_pointer_cast<Text>(obj);
        if(!textObj) return;

        string oldFontFamily = textObj->getFontFamily();
        string newFontFamily = fontFamily.toStdString();
        if(oldFontFamily == newFontFamily) return;
        emit objectModified(
            [textObj, oldFontFamily](){textObj->setFontFamily(oldFontFamily);},
            [textObj, newFontFamily](){textObj->setFontFamily(newFontFamily);},
            "changed font family from " + oldFontFamily + " to " + newFontFamily);
        update();
    }
}

void Canvas::setSelectedFontSize(int fontSize)
{
    this->fontSize = fontSize;

    if (auto obj = selectedObject.lock())
    {
        auto textObj = dynamic_pointer_cast<Text>(obj);
        if(!textObj) return;

        int oldFontSize = textObj->getFontSize();
        int newFontSize = fontSize;
        if(oldFontSize == newFontSize) return;
        emit objectModified(
            [textObj, oldFontSize](){textObj->setFontSize(oldFontSize);},
            [textObj, newFontSize](){textObj->setFontSize(newFontSize);},
            "changed font size from " + to_string(oldFontSize) + " to " + to_string(newFontSize));
        update();
    }
}

void Canvas::commitText(double x, double y, const QString& text)
{
    emit objectCreated(make_shared<Text>(x, y, text.toStdString(), "Arial", 12, strokeWidth, strokeColor.name().toStdString(), fillColor.name().toStdString()));
}


