#include "FreeHand.hpp"
using namespace std;

FreeHand::FreeHand(const vector<CubicBezier>& pts, int sw, const string &sc, const string &fc): points(pts), GraphicObject(0, 0, sw, sc, fc)
{
    if (!points.empty())
    {
        QPainterPath path;
        path.moveTo(points[0].p0);

        for (const auto& cb : points)
        path.cubicTo(cb.c1, cb.c2, cb.p1);

        QRectF boundingRect = path.boundingRect();
        width = boundingRect.width();
        height = boundingRect.height();
        boundingTopLeft = QPointF(boundingRect.x(), boundingRect.y());
    }
}

FreeHand::~FreeHand() = default;

QPointF FreeHand::getTopLeft()
{
    return boundingTopLeft;
}

void FreeHand::setTopLeft(QPointF& pos)
{
    boundingTopLeft = pos;
}

void FreeHand::setPoints(vector<CubicBezier>& pts)
{
    points = pts;
}

vector<CubicBezier> FreeHand::getPoints()
{
    return points;
}

shared_ptr<GraphicObject> FreeHand::clone()
{
    return make_shared<FreeHand>(points, strokeWidth, strokeColor, fillColor);
}

string FreeHand::toSvgString()
{
    string s = "<path d=\"M ";
    for (size_t i = 0; i < points.size(); ++i)
    {
        auto& cb = points[i];
        if (i == 0)
        {
            s += to_string(cb.p0.x()) + " " + to_string(cb.p0.y()) + " ";
        }
        s += "C " + to_string(cb.c1.x()) + " " + to_string(cb.c1.y()) + ", "
             + to_string(cb.c2.x()) + " " + to_string(cb.c2.y()) + ", "
             + to_string(cb.p1.x()) + " " + to_string(cb.p1.y()) + " ";
    }
    return s + "\" "
           "stroke=\"" + strokeColor + "\" "
           "stroke-width=\"" + to_string(strokeWidth) + "\" "
           "fill=\"" + fillColor + "\" "
           "/>";
}

void FreeHand::draw(QPainter& painter)
{
    if (points.empty()) return;

    QPainterPath path;
    path.moveTo(points[0].p0);

    for (const auto& cb : points)
    {
        path.cubicTo(cb.c1, cb.c2, cb.p1);
    }

    painter.setPen(QPen(QColor(QString::fromStdString(strokeColor)), strokeWidth));
    painter.setBrush(QBrush(QColor(QString::fromStdString(fillColor))));
    painter.drawPath(path);
}

bool FreeHand::contains(QPointF point)
{
    QPainterPath path;
    path.moveTo(points[0].p0);

    for (const auto& cb : points)
        path.cubicTo(cb.c1, cb.c2, cb.p1);

    QPainterPathStroker stroker;
    stroker.setWidth(strokeWidth + 10);

    QPainterPath outline = stroker.createStroke(path);
    return outline.contains(point);
}

QRect FreeHand::getBoundingBox()
{
    return QRect(boundingTopLeft.x(), boundingTopLeft.y(), width, height);
}
