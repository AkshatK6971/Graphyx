#pragma once
#include "GraphicObject.hpp"

class Rectangle : public GraphicObject
{
    private:
    double x;
    double y;
    double rx;
    double ry;

    public:
    Rectangle(double x, double y, double h, double w, double rx, double ry, int sw, const std::string &sc, const std::string &fc);
    ~Rectangle();
    double getX();
    double getY();
    double getRx();
    double getRy();
    void setX(double x);
    void setY(double y);
    void setRx(double rx);
    void setRy(double ry);
    void setWidth(double w);
    void setHeight(double h);
    std::shared_ptr<GraphicObject> clone() override;
    std::string toSvgString() override;
    void draw(QPainter &painter) override;
    bool contains(QPointF point) override;
    QRect getBoundingBox() override;
};