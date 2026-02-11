#pragma once
#include <string>
#include <QPainter>
#include <QPainterPath>

class GraphicObject
{
    protected:
    double height;
    double width;
    int strokeWidth;
    std::string strokeColor;
    std::string fillColor;

    public:
    GraphicObject(double h, double w, int sw, const std::string &sc, const std::string &fc);
    virtual ~GraphicObject();
    double getHeight();
    double getWidth();
    int getStrokeWidth();
    std::string getStrokeColor();
    std::string getFillColor();
    void setFillColor(const std::string &color);
    void setStrokeColor(const std::string &color);
    void setStrokeWidth(int width);
    virtual std::shared_ptr<GraphicObject> clone() = 0;
    virtual std::string toSvgString() = 0;
    virtual void draw(QPainter &painter) = 0;
    virtual bool contains(QPointF point) = 0;
    virtual QRect getBoundingBox() = 0;
};