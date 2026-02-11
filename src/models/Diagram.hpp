#pragma once
#include "GraphicObject.hpp"
#include <vector>
#include <memory>

class Diagram
{
    private:
    double width;
    double height;
    std::vector<std::shared_ptr<GraphicObject>> objects;

    public:
    Diagram(double width, double height);
    ~Diagram();
    double getWidth();
    double getHeight();
    void setWidth(double width);
    void setHeight(double height);
    std::vector<std::shared_ptr<GraphicObject>>& getObjects();
    void addObject(std::shared_ptr<GraphicObject> obj);
    void removeObject(std::shared_ptr<GraphicObject> obj);
};