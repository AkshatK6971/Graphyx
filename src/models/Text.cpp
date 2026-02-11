#include "Text.hpp"
using namespace std;

Text::Text(double x, double y, const string& content, const string& fontFamily, int fontSize, int sw, const string& sc, const string& fc)
    : x(x), y(y), content(content), fontFamily(fontFamily), fontSize(fontSize), GraphicObject(-1, -1, sw, sc, fc) {}

Text::~Text() = default;

double Text::getX()
{
    return x;
}

double Text::getY()
{
    return y;
}

string Text::getFontFamily()
{
    return fontFamily;
}

int Text::getFontSize()
{
    return fontSize;
}

string Text::getContent()
{
    return content;
}

void Text::setX(double x)
{
    this->x = x;
}

void Text::setY(double y)
{
    this->y = y;
}

void Text::setFontFamily(const string& fontFamily)
{
    this->fontFamily = fontFamily;
}

void Text::setFontSize(int fontSize)
{
    this->fontSize = fontSize;
}

shared_ptr<GraphicObject> Text::clone()
{
    return make_shared<Text>(x, y, content, fontFamily, fontSize, strokeWidth, strokeColor, fillColor);
}

string Text::toSvgString()
{
    return "<text x=\"" + to_string(x) + "\" y=\"" + to_string(y) +
           "\" font-family=\"" + fontFamily + "\" font-size=\"" + to_string(fontSize) +
           "\" fill=\"" + fillColor + "\">" + content + "</text>";
}

void Text::draw(QPainter &painter)
{
    QPen pen(QColor(QString::fromStdString(strokeColor)));
    pen.setWidth(strokeWidth);
    painter.setPen(pen);
    QFont font(QString::fromStdString(fontFamily), fontSize);
    painter.setFont(font);
    painter.drawText(x, y, QString::fromStdString(content));
}

bool Text::contains(QPointF point)
{
    QFont font(QString::fromStdString(fontFamily), fontSize);
    QFontMetrics metrics(font);
    int textWidth = metrics.horizontalAdvance(QString::fromStdString(content));
    int textHeight = metrics.height();
    return point.x() >= x && point.x() <= x + textWidth && point.y() >= y - textHeight && point.y() <= y;
}

QRect Text::getBoundingBox()
{
    QFont font(QString::fromStdString(fontFamily), fontSize);
    QFontMetrics fm(font);

    int textWidth  = fm.horizontalAdvance(QString::fromStdString(content));
    int ascent     = fm.ascent();
    int descent    = fm.descent();

    int boxX = x;
    int boxY = y - ascent;
    int boxH = ascent + descent;
    return QRect(boxX, boxY, textWidth, boxH);
}

