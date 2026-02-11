#include "PropertyPanel.hpp"
#include "../models/Circle.hpp"
#include "../models/Rectangle.hpp"
#include "../models/Line.hpp"
#include "../models/Polygon.hpp"
#include "../models/Text.hpp"
#include "../models/FreeHand.hpp"
#include <string>
#include <QLabel>
using namespace std;

PropertyPanel::PropertyPanel(QWidget *parent) : QDockWidget(parent)
{
    setWindowTitle("Object Properties");
    setMinimumWidth(200);
    layout = new QFormLayout;
    QWidget *container = new QWidget(this);
    container->setLayout(layout);
    setWidget(container);
}

PropertyPanel::~PropertyPanel() = default;

void PropertyPanel::setMaxDimensions(double width, double height)
{
    maxWidth = width;
    maxHeight = height;
}

void PropertyPanel::setObject(GraphicObject* object)
{
    currentSelectedObject = object;
    clearForm();
    if(!object) return;

    if(auto circle = dynamic_cast<Circle*>(object))
    {
        layout->addRow("Center X:", createDoubleSpinBox(circle->getX(), 0.5, 0, maxWidth, 2, [this, circle](double value)
            {
                double oldValue = circle->getX();
                emit objectModified(
                    [circle, oldValue]() {circle->setX(oldValue);},
                    [circle, value]() {circle->setX(value);},
                    "changed center X of circle from " + to_string(oldValue) + " to " + to_string(value));
            }));

        layout->addRow("Center Y:", createDoubleSpinBox(circle->getY(), 0.5, 0, maxHeight, 2, [this, circle](double value)
            {
                double oldValue = circle->getY();
                emit objectModified(
                    [circle, oldValue]() {circle->setY(oldValue);},
                    [circle, value]() {circle->setY(value);},
                    "changed center Y of circle from " + to_string(oldValue) + " to " + to_string(value));
            }));

        layout->addRow("Radius:", createDoubleSpinBox(circle->getRadius(), 0.5, 0, maxWidth, 2, [this, circle](double value)
        {
            double oldValue = circle->getRadius();
            emit objectModified(
                [circle, oldValue]() {circle->setRadius(oldValue);},
                [circle, value]() {circle->setRadius(value);},
                "changed radius of circle from " + to_string(oldValue) + " to " + to_string(value));
        }));

        layout->addRow(new QLabel("Fill Color: " + QString::fromStdString(circle->getFillColor())));
        layout->addRow(new QLabel("Stroke Color: " + QString::fromStdString(circle->getStrokeColor())));
        layout->addRow(new QLabel("Stroke Width: " + QString::number(circle->getStrokeWidth())));
    }

    else if(auto rect = dynamic_cast<Rectangle*>(object))
    {
        layout->addRow("Height:", createDoubleSpinBox(rect->getHeight(), 0.5, 0, maxHeight, 2, [this, rect](double value)
        {
            double oldValue = rect->getHeight();
            emit objectModified(
                [rect, oldValue]() {rect->setHeight(oldValue);},
                [rect, value]() {rect->setHeight(value);},
                "changed height of rectangle from " + to_string(oldValue) + " to " + to_string(value));
        }));

        layout->addRow("Width:", createDoubleSpinBox(rect->getWidth(), 0.5, 0, maxWidth, 2, [this, rect](double value)
        {
            double oldValue = rect->getWidth();
            emit objectModified(
                [rect, oldValue]() {rect->setWidth(oldValue);},
                [rect, value]() {rect->setWidth(value);},
                "changed width of rectangle from " + to_string(oldValue) + " to " + to_string(value));
        }));

        layout->addRow("X:", createDoubleSpinBox(rect->getX(), 0.5, 0, maxWidth, 2, [this, rect](double value)
        {
            double oldValue = rect->getX();
            emit objectModified(
                [rect, oldValue]() {rect->setX(oldValue);},
                [rect, value]() {rect->setX(value);},
                "changed X of rectangle from " + to_string(oldValue) + " to " + to_string(value));
        }));

        layout->addRow("Y:", createDoubleSpinBox(rect->getY(), 0.5, 0, maxHeight, 2, [this, rect](double value)
        {
            double oldValue = rect->getY();
            emit objectModified(
                [rect, oldValue]() {rect->setY(oldValue);},
                [rect, value]() {rect->setY(value);},
                "changed Y of rectangle from " + to_string(oldValue) + " to " + to_string(value));
        }));

        layout->addRow("Rx:", createDoubleSpinBox(rect->getRx(), 0.5, 0, maxWidth, 2, [this, rect](double value)
        {
            double oldValue = rect->getRx();
            emit objectModified(
                [rect, oldValue]() {rect->setRx(oldValue);},
                [rect, value]() {rect->setRx(value);},
                "changed Rx of rectangle from " + to_string(oldValue) + " to " + to_string(value));
        }));

        layout->addRow("Ry:", createDoubleSpinBox(rect->getRy(), 0.5, 0, maxHeight, 2, [this, rect](double value)
        {
            double oldValue = rect->getRy();
            emit objectModified(
                [rect, oldValue]() {rect->setRy(oldValue);},
                [rect, value]() {rect->setRy(value);},
                "changed Ry of rectangle from " + to_string(oldValue) + " to " + to_string(value));
        }));

        layout->addRow(new QLabel("Fill Color: " + QString::fromStdString(rect->getFillColor())));
        layout->addRow(new QLabel("Stroke Color: " + QString::fromStdString(rect->getStrokeColor())));
        layout->addRow(new QLabel("Stroke Width: " + QString::number(rect->getStrokeWidth())));
    }

    else if(auto line = dynamic_cast<Line*>(object))
    {
        layout->addRow("X1:", createDoubleSpinBox(line->getX1(), 0.5, 0, maxWidth, 2, [this, line](double value)
        {
            double oldValue = line->getX1();
            emit objectModified(
                [line, oldValue]() {line->setX1(oldValue);},
                [line, value]() {line->setX1(value);},
                "changed X1 of line from " + to_string(oldValue) + " to " + to_string(value));
        }));

        layout->addRow("Y1:", createDoubleSpinBox(line->getY1(), 0.5, 0, maxHeight, 2, [this, line](double value)
        {
            double oldValue = line->getY1();
            emit objectModified(
                [line, oldValue]() {line->setY1(oldValue);},
                [line, value]() {line->setY1(value);},
                "changed Y1 of line from " + to_string(oldValue) + " to " + to_string(value));
        }));

        layout->addRow("X2:", createDoubleSpinBox(line->getX2(), 0.5, 0, maxWidth, 2, [this, line](double value)
        {
            double oldValue = line->getX2();
            emit objectModified(
                [line, oldValue]() {line->setX2(oldValue);},
                [line, value]() {line->setX2(value);},
                "changed X2 of line from " + to_string(oldValue) + " to " + to_string(value));
        }));

        layout->addRow("Y2:", createDoubleSpinBox(line->getY2(), 0.5, 0, maxHeight, 2, [this, line](double value)
        {
            double oldValue = line->getY2();
            emit objectModified(
                [line, oldValue]() {line->setY2(oldValue);},
                [line, value]() {line->setY2(value);},
                "changed Y2 of line from " + to_string(oldValue) + " to " + to_string(value));
        }));

        layout->addRow(new QLabel("Stroke Color: " + QString::fromStdString(line->getStrokeColor())));
        layout->addRow(new QLabel("Stroke Width: " + QString::number(line->getStrokeWidth())));
    }

    else if(auto polygon = dynamic_cast<Polygon*>(object))
    {
        layout->addRow("Side Length:", createDoubleSpinBox(polygon->getSideLength(), 0.5, 0, maxWidth, 2, [this, polygon](double value)
        {
            double oldValue = polygon->getSideLength();
            emit objectModified(
                [polygon, oldValue]() {polygon->setSideLength(oldValue);},
                [polygon, value]() {polygon->setSideLength(value);},
                "changed side length of polygon from " + to_string(oldValue) + " to " + to_string(value));
        }));


        layout->addRow(new QLabel("Number of Sides: " + QString::number(polygon->getSides())));
        layout->addRow(new QLabel("Vertices:"));
        for (const auto& point : polygon->getPoints())
        {
            layout->addRow(new QLabel(QString::fromStdString("  (" + to_string(point.x()) + ", " + to_string(point.y()) + ")")));
        }

        layout->addRow(new QLabel("Fill Color: " + QString::fromStdString(polygon->getFillColor())));
        layout->addRow(new QLabel("Stroke Color: " + QString::fromStdString(polygon->getStrokeColor())));
        layout->addRow(new QLabel("Stroke Width: " + QString::number(polygon->getStrokeWidth())));
    }

    else if(auto text = dynamic_cast<Text*>(object))
    {
        QLabel* contentLabel = new QLabel("Content: " + QString::fromStdString(text->getContent()));
        contentLabel->setWordWrap(true);
        layout->addRow(contentLabel);
        layout->addRow(new QLabel("Font Size: " + QString::number(text->getFontSize())));
        layout->addRow(new QLabel("Font Family: " + QString::fromStdString(text->getFontFamily())));
        layout->addRow(new QLabel("Stroke Color: " + QString::fromStdString(text->getStrokeColor())));
    }

    else if(auto freeHand = dynamic_cast<FreeHand*>(object))
    {
        layout->addRow(new QLabel("Fill Color: " + QString::fromStdString(freeHand->getFillColor())));
        layout->addRow(new QLabel("Stroke Color: " + QString::fromStdString(freeHand->getStrokeColor())));
        layout->addRow(new QLabel("Stroke Width: " + QString::number(freeHand->getStrokeWidth())));
    }
}

void PropertyPanel::clear()
{
    currentSelectedObject = nullptr;
    clearForm();
}

void PropertyPanel::clearForm()
{
    while (QLayoutItem *item = layout->takeAt(0))
    {
        delete item->widget();
        delete item;
    }
}

QDoubleSpinBox* PropertyPanel::createDoubleSpinBox(double value, double step, double min, double max, int decimals, std::function<void(double)> onChange)
{
    QDoubleSpinBox* spinBox = new QDoubleSpinBox;
    spinBox->setRange(min, max);
    spinBox->setSingleStep(step);
    spinBox->setDecimals(decimals);
    spinBox->setValue(value);
    connect(spinBox, &QDoubleSpinBox::valueChanged, this, [onChange](double newValue){
        onChange(newValue);
    });
    return spinBox;
}