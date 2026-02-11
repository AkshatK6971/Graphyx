#include "GraphicObject.hpp"
#include <iostream>
using namespace std;

GraphicObject::GraphicObject(double h, double w, int sw, const string &sc, const string &fc)
    : height(h), width(w), strokeWidth(sw), strokeColor(sc), fillColor(fc) {}

GraphicObject::~GraphicObject() = default;

double GraphicObject::getHeight()
{
    return height;
}

double GraphicObject::getWidth()
{
    return width;
}

int GraphicObject::getStrokeWidth()
{
    return strokeWidth;
}

std::string GraphicObject::getStrokeColor()
{
    return strokeColor;
}

std::string GraphicObject::getFillColor()
{
    return fillColor;
}

void GraphicObject::setFillColor(const std::string &color)
{
    fillColor = color;
}

void GraphicObject::setStrokeColor(const std::string &color)
{
    strokeColor = color;
}

void GraphicObject::setStrokeWidth(int width)
{
    strokeWidth = width;
}
