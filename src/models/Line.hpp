#pragma once
#include "GraphicObject.hpp"

class Line: public GraphicObject
{
    private:
    double x1;
    double y1;
    double x2;
    double y2;

    public:
    Line(double x1, double y1, double x2, double y2, int sw, const std::string &sc, const std::string &fc);
    ~Line();
    double getX1();
    double getY1();
    double getX2();
    double getY2();
    void setX1(double x);
    void setY1(double y);
    void setX2(double x);
    void setY2(double y);
    void setDimensions();
    std::shared_ptr<GraphicObject> clone() override;
    std::string toSvgString() override;
    void draw(QPainter &painter) override;
    bool contains(QPointF point) override;
    QRect getBoundingBox() override;
};