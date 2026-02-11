#pragma once
#include "GraphicObject.hpp"

class Circle : public GraphicObject
{
    private:
    double cx;
    double cy;
    double radius;

    public:
    Circle(double cx, double cy, double radius, int sw, const std::string &sc, const std::string &fc);
    ~Circle();
    double getX();
    double getY();
    double getRadius();
    void setX(double x);
    void setY(double y);
    void setRadius(double r);
    std::shared_ptr<GraphicObject> clone() override;
    std::string toSvgString() override;
    void draw(QPainter &painter) override;
    bool contains(QPointF point) override;
    QRect getBoundingBox() override;
};