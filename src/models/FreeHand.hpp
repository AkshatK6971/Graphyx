#pragma once
#include "GraphicObject.hpp"
#include <vector>

class CubicBezier
{
    public:
    QPointF p0;
    QPointF c1;
    QPointF c2;
    QPointF p1;
};

class FreeHand : public GraphicObject
{
    private:
    QPointF boundingTopLeft;
    std::vector<CubicBezier> points;

    public:
    FreeHand(const std::vector<CubicBezier>& pts, int sw, const std::string &sc, const std::string &fc);
    ~FreeHand();
    QPointF getTopLeft();
    void setTopLeft(QPointF& pos);
    void setPoints(std::vector<CubicBezier>& pts);
    std::vector<CubicBezier> getPoints();
    std::shared_ptr<GraphicObject> clone() override;
    std::string toSvgString() override;
    void draw(QPainter &painter) override;
    bool contains(QPointF point) override;
    QRect getBoundingBox() override;
};
