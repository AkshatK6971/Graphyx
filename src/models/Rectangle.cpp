#include "Rectangle.hpp"
using namespace std;

Rectangle::Rectangle(double x, double y, double h, double w, double rx, double ry, int sw, const string &sc, const string &fc)
    : GraphicObject(h, w, sw, sc, fc), x(x), y(y), rx(rx), ry(ry) {}

Rectangle::~Rectangle() = default;

double Rectangle::getX()
{
    return x;
}

double Rectangle::getY()
{
    return y;
}

double Rectangle::getRx()
{
    return rx;
}

double Rectangle::getRy()
{
    return ry;
}

void Rectangle::setX(double x)
{
    this->x = x;
}

void Rectangle::setY(double y)
{
    this->y = y;
}

void Rectangle::setRx(double rx)
{
    this->rx = rx;
}

void Rectangle::setRy(double ry)
{
    this->ry = ry;
}

void Rectangle::setWidth(double w)
{
    width = w;
}

void Rectangle::setHeight(double h)
{
    height = h;
}

shared_ptr<GraphicObject> Rectangle::clone()
{
    return make_shared<Rectangle>(x, y, height, width, rx, ry, strokeWidth, strokeColor, fillColor);
}

string Rectangle::toSvgString()
{
    return "<rect x=\"" + to_string(x) + "\" y=\"" + to_string(y) +
           "\" width=\"" + to_string(width) + "\" height=\"" + to_string(height) +
           "\" rx=\"" + to_string(rx) + "\" ry=\"" + to_string(ry) +
           "\" stroke=\"" + strokeColor + "\" stroke-width=\"" + to_string(strokeWidth) +
           "\" fill=\"" + fillColor + "\" />";
}

void Rectangle::draw(QPainter &painter)
{
    QPen pen(QColor(QString::fromStdString(strokeColor)));
    pen.setWidth(strokeWidth);
    painter.setPen(pen);
    painter.setBrush(QColor(QString::fromStdString(fillColor)));
    painter.drawRoundedRect(x, y, width, height, rx, ry);
}

bool Rectangle::contains(QPointF point)
{
    return point.x() >= x && point.x() <= x + width && point.y() >= y && point.y() <= y + height;
}

QRect Rectangle::getBoundingBox()
{
    return QRect(x, y, width, height);
}