#pragma once
#include "GraphicObject.hpp"

class Text: public GraphicObject
{
    private:
    double x;
    double y;
    std::string content;
    std::string fontFamily;
    int fontSize;

    public:
    Text(double x, double y, const std::string& content, const std::string& fontFamily, int fontSize, int sw, const std::string& sc, const std::string& fc);
    ~Text();
    double getX();
    double getY();
    std::string getFontFamily();
    int getFontSize();
    void setX(double x);
    void setY(double y);
    void setFontFamily(const std::string& fontFamily);
    void setFontSize(int fontSize);
    std::string getContent();
    std::shared_ptr<GraphicObject> clone() override;
    std::string toSvgString() override;
    void draw(QPainter &painter) override;
    bool contains(QPointF point) override;
    QRect getBoundingBox() override;
};