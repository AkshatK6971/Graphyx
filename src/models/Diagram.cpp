#include "Diagram.hpp"
using namespace std;

Diagram::Diagram(double width, double height) : width(width), height(height), objects() {}

Diagram::~Diagram() = default;

double Diagram::getWidth()
{
    return width;
}

double Diagram::getHeight()
{
    return height;
}

void Diagram::setWidth(double width)
{
    this->width = width;
}

void Diagram::setHeight(double height)
{
    this->height = height;
}

vector<shared_ptr<GraphicObject>>& Diagram::getObjects()
{
    return objects;
}

void Diagram::addObject(shared_ptr<GraphicObject> obj)
{
    objects.push_back(obj);
}

void Diagram::removeObject(shared_ptr<GraphicObject> obj)
{
    objects.erase(remove(objects.begin(), objects.end(), obj), objects.end());
}