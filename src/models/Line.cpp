#include "Line.hpp"
using namespace std;

Line::Line(double x1, double y1, double x2, double y2, int sw, const string &sc, const string &fc)
    : GraphicObject(abs(y2-y1), abs(x2-x1), sw, sc, fc), x1(x1), y1(y1), x2(x2), y2(y2) {}

Line::~Line() = default;

double Line::getX1()
{
    return x1;
}

double Line::getY1()
{
    return y1;
}

double Line::getX2()
{
    return x2;
}

double Line::getY2()
{
    return y2;
}

void Line::setX1(double x)
{
    x1 = x;
    setDimensions();
}

void Line::setY1(double y)
{
    y1 = y;
    setDimensions();
}

void Line::setX2(double x)
{
    x2 = x;
    setDimensions();
}

void Line::setY2(double y)
{
    y2 = y;
    setDimensions();
}

void Line::setDimensions()
{
    width = abs(x2 - x1);
    height = abs(y2 - y1);
}

shared_ptr<GraphicObject> Line::clone()
{
    return make_shared<Line>(x1, y1, x2, y2, strokeWidth, strokeColor, fillColor);
}
string Line::toSvgString()
{
    return "<line x1=\"" + to_string(x1) + "\" y1=\"" + to_string(y1) +
           "\" x2=\"" + to_string(x2) + "\" y2=\"" + to_string(y2) +
           "\" stroke=\"" + strokeColor + "\" stroke-width=\"" + to_string(strokeWidth) +
           "\" />";
}

void Line::draw(QPainter &painter)
{
    QPen pen(QColor(QString::fromStdString(strokeColor)));
    pen.setWidth(strokeWidth);
    painter.setPen(pen);
    painter.drawLine(x1, y1, x2, y2);
}

bool Line::contains(QPointF point)
{
    const double tolerance = 3.0;
    double A = y2 - y1;
    double B = x1 - x2;
    double C = x2 * y1 - x1 * y2;

    double distance = abs(A * point.x() + B * point.y() + C) / sqrt(A * A + B * B);
    if (distance > tolerance) return false;

    int minX = min(x1, x2) - tolerance;
    int maxX = max(x1, x2) + tolerance;
    int minY = min(y1, y2) - tolerance;
    int maxY = max(y1, y2) + tolerance;

    return (point.x() >= minX && point.x() <= maxX && point.y() >= minY && point.y() <= maxY);
}

QRect Line::getBoundingBox()
{
    int minX = min(x1, x2);
    int minY = min(y1, y2);
    int maxX = max(x1, x2);
    int maxY = max(y1, y2);
    return QRect(minX, minY, width, height);
}
