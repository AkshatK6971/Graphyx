#include "Polygon.hpp"
using namespace std;

Polygon::Polygon(int sides, double sideLength, const vector<QPointF>& pts, int sw, const string &sc, const string &fc)
    : sides(sides), sideLength(sideLength), points(pts), GraphicObject(0, 0, sw, sc, fc)
{
    double minX = pts[0].x();
    double maxX = pts[0].x();
    double minY = pts[0].y();
    double maxY = pts[0].y();

    for (const auto& point : pts) {
        minX = min(minX, point.x());
        maxX = max(maxX, point.x());
        minY = min(minY, point.y());
        maxY = max(maxY, point.y());
    }

    this->width = maxX - minX;
    this->height = maxY - minY;
}

Polygon::~Polygon() = default;

double Polygon::getSideLength()
{
    return sideLength;
}

int Polygon::getSides()
{
    return sides;
}

vector<QPointF> Polygon::getPoints()
{
    return points;
}

void Polygon::setPoints(vector<QPointF>& pts)
{
    points = pts;
}

void Polygon::setSideLength(double length)
{
    sideLength = length;

    double radius = sideLength / (2 * sin(M_PI / sides));
    QPointF c = centroid();

    double dx = points[0].x() - c.x();
    double dy = points[0].y() - c.y();
    double startAngle = atan2(dy, dx);

    points.clear();

    double angleStep = 2 * M_PI / sides;
    for (int i = 0; i < sides; ++i)
    {
        double angle = startAngle + i * angleStep;
        double x = c.x() + radius * cos(angle);
        double y = c.y() + radius * sin(angle);
        points.emplace_back(QPointF(x, y));
    }
}

QPointF Polygon::centroid()
{
    QPointF c(0, 0);
    for (const auto& p : points)
        c += p;

    return c/sides;
}

shared_ptr<GraphicObject> Polygon::clone()
{
    return make_shared<Polygon>(sides, sideLength, points, strokeWidth, strokeColor, fillColor);
}

string Polygon::toSvgString()
{
    string pointsStr;
    for (const auto& point : points) {
        pointsStr += to_string(point.x()) + "," + to_string(point.y()) + " ";
    }
    if (!pointsStr.empty()) {
        pointsStr.pop_back();
    }

    return "<polygon points=\"" + pointsStr +
           "\" stroke=\"" + strokeColor + "\" stroke-width=\"" + to_string(strokeWidth) +
           "\" fill=\"" + fillColor + "\" />";
}

void Polygon::draw(QPainter &painter)
{
    QPen pen(QColor(QString::fromStdString(strokeColor)));
    pen.setWidth(strokeWidth);
    painter.setPen(pen);
    painter.setBrush(QColor(QString::fromStdString(fillColor)));

    painter.drawConvexPolygon(points.data(), static_cast<int>(points.size()));
}

bool Polygon::contains(QPointF point)
{
    QPolygon qPolygon;
    for (const auto& point : points) {
        qPolygon << point.toPoint();
    }
    return qPolygon.containsPoint(point.toPoint(), Qt::OddEvenFill);
}

QRect Polygon::getBoundingBox()
{
    double minX = points[0].x();
    double maxX = points[0].x();
    double minY = points[0].y();
    double maxY = points[0].y();

    for (const auto& point : points) {
        minX = min(minX, point.x());
        maxX = max(maxX, point.x());
        minY = min(minY, point.y());
        maxY = max(maxY, point.y());
    }

    return QRect(minX, minY, maxX - minX, maxY - minY);
}