#include "Circle.hpp"
using namespace std;

Circle::Circle(double cx, double cy, double radius, int sw, const string &sc, const string &fc)
    : GraphicObject(2*radius, 2*radius, sw, sc, fc), cx(cx), cy(cy), radius(radius) {}

Circle::~Circle() = default;

double Circle::getX()
{
    return cx;
}

double Circle::getY()
{
    return cy;
}

double Circle::getRadius()
{
    return radius;
}

void Circle::setX(double x)
{
    cx = x;
}

void Circle::setY(double y)
{
    cy = y;
}

void Circle::setRadius(double r)
{
    radius = r;
    width = 2 * r;
    height = 2 * r;
}

shared_ptr<GraphicObject> Circle::clone()
{
    return make_shared<Circle>(cx, cy, radius, strokeWidth, strokeColor, fillColor);
}

string Circle::toSvgString()
{
    return "<circle cx=\"" + to_string(cx) + "\" cy=\"" + to_string(cy) + "\" r=\"" + to_string(radius) +
           "\" stroke=\"" + strokeColor + "\" stroke-width=\"" + to_string(strokeWidth) +
           "\" fill=\"" + fillColor + "\" />";
}

void Circle::draw(QPainter &painter)
{
    QPen pen(QColor(QString::fromStdString(strokeColor)));
    pen.setWidth(strokeWidth);
    painter.setPen(pen);
    painter.setBrush(QColor(QString::fromStdString(fillColor)));
    painter.drawEllipse(cx - radius, cy - radius, width, height);
}

bool Circle::contains(QPointF point)
{
    int dx = point.x() - cx;
    int dy = point.y() - cy;
    return (dx * dx + dy * dy) <= (radius * radius);
}

QRect Circle::getBoundingBox()
{
    return QRect(cx - radius, cy - radius, width, height);
}