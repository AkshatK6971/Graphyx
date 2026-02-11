#pragma once
#include "GraphicObject.hpp"
#include <vector>

class Polygon : public GraphicObject
{
    private:
    int sides;
    double sideLength;
    std::vector<QPointF> points;

    public:
    Polygon(int sides, double sideLength, const std::vector<QPointF>& pts, int sw, const std::string &sc, const std::string &fc);
    ~Polygon();
    double getSideLength();
    int getSides();
    std::vector<QPointF> getPoints();
    void setPoints(std::vector<QPointF>& pts);
    void setSideLength(double length);
    QPointF centroid();
    std::shared_ptr<GraphicObject> clone() override;
    std::string toSvgString() override;
    void draw(QPainter &painter) override;
    bool contains(QPointF point) override;
    QRect getBoundingBox() override;
};