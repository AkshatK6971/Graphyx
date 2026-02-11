#include "SvgParser.hpp"
#include "../models/Circle.hpp"
#include "../models/Line.hpp"
#include "../models/Rectangle.hpp"
#include "../models/Text.hpp"
#include "../models/FreeHand.hpp"
#include "../models/Polygon.hpp"
#include <fstream>
#include <iostream>
using namespace std;

shared_ptr<Diagram> SvgParser::parseFile(const string& filename)
{
    ifstream file(filename);
    string line;
    bool insideTag = false;
    string tagBuffer;
    shared_ptr<Diagram> diagram;

    if(!file)
    {
        cerr << "Error opening file: " << filename << endl;
        return nullptr;
    }

    while(getline(file, line))
    {
        if (!insideTag && line.find('<') != string::npos)
        {
            insideTag = true;
            tagBuffer.clear();
        }
        if (insideTag)
        tagBuffer += " " + line;

        if (insideTag && line.find('>') != string::npos)
        {
            insideTag = false;
            size_t firstLt = tagBuffer.find('<');
            if (firstLt != string::npos && firstLt + 1 < tagBuffer.size() && tagBuffer[firstLt + 1] == '/')
                continue;
            string& line = tagBuffer;

            size_t pos = line.find('<');
            if (pos != string::npos)
            {
                size_t endPos = line.find(' ', pos);
                if (endPos == string::npos)
                    endPos = line.find('>', pos);
                string tag = line.substr(pos + 1, endPos - pos - 1);

                size_t fcPos = line.find("fill=");
                size_t scPos = line.find("stroke=");
                size_t swPos = line.find("stroke-width=");
                string fillColor = (fcPos != string::npos) ? line.substr(fcPos + 6, line.find('"', fcPos + 6) - (fcPos + 6)) : "white";
                string strokeColor = (scPos != string::npos) ? line.substr(scPos + 8, line.find('"', scPos + 8) - (scPos + 8)) : "black";
                int strokeWidth = (swPos != string::npos) ? stoi(line.substr(swPos + 14, line.find('"', swPos + 14) - (swPos + 14))) : 1;

                if(tag == "svg")
                {
                    size_t widthPos = line.find("width=");
                    size_t heightPos = line.find("height=");
                    if (widthPos != string::npos && heightPos != string::npos)
                    {
                        double width = stod(line.substr(widthPos + 7, line.find('"', widthPos + 7) - (widthPos + 7)));
                        double height = stod(line.substr(heightPos + 8, line.find('"', heightPos + 8) - (heightPos + 8)));
                        diagram = make_shared<Diagram>(width, height);
                    }
                }
                else if (tag == "circle")
                {
                    size_t cxPos = line.find("cx=");
                    size_t cyPos = line.find("cy=");
                    size_t rPos = line.find("r=");
                    if (cxPos != string::npos && cyPos != string::npos && rPos != string::npos)
                    {
                        double cx = stod(line.substr(cxPos + 4, line.find('"', cxPos + 4) - (cxPos + 4)));
                        double cy = stod(line.substr(cyPos + 4, line.find('"', cyPos + 4) - (cyPos + 4)));
                        double r = stod(line.substr(rPos + 3, line.find('"', rPos + 3) - (rPos + 3)));
                        diagram->addObject(make_shared<Circle>(cx, cy, r, strokeWidth, strokeColor, fillColor));
                    }
                }
                else if (tag == "rect")
                {
                    size_t xPos = line.find("x=");
                    size_t yPos = line.find("y=");
                    size_t widthPos = line.find("width=");
                    size_t heightPos = line.find("height=");
                    size_t rxPos = line.find("rx=");
                    size_t ryPos = line.find("ry=");

                    double rx = (rxPos != string::npos) ? stod(line.substr(rxPos + 4, line.find('"', rxPos + 4) - (rxPos + 4))) : 0;
                    double ry = (ryPos != string::npos) ? stod(line.substr(ryPos + 4, line.find('"', ryPos + 4) - (ryPos + 4))) : 0;
                    if (xPos != string::npos && yPos != string::npos && widthPos != string::npos && heightPos != string::npos)
                    {
                        double x = stod(line.substr(xPos + 3, line.find('"', xPos + 3) - (xPos + 3)));
                        double y = stod(line.substr(yPos + 3, line.find('"', yPos + 3) - (yPos + 3)));
                        double w = stod(line.substr(widthPos + 7, line.find('"', widthPos + 7) - (widthPos + 7)));
                        double h = stod(line.substr(heightPos + 8, line.find('"', heightPos + 8) - (heightPos + 8)));
                        diagram->addObject(make_shared<Rectangle>(x, y, h, w, rx, ry, strokeWidth, strokeColor, fillColor));
                    }
                }
                else if (tag == "line")
                {
                    size_t x1Pos = line.find("x1=");
                    size_t y1Pos = line.find("y1=");
                    size_t x2Pos = line.find("x2=");
                    size_t y2Pos = line.find("y2=");

                    if (x1Pos != string::npos && y1Pos != string::npos && x2Pos != string::npos && y2Pos != string::npos)
                    {
                        double x1 = stod(line.substr(x1Pos + 4, line.find('"', x1Pos + 4) - (x1Pos + 4)));
                        double y1 = stod(line.substr(y1Pos + 4, line.find('"', y1Pos + 4) - (y1Pos + 4)));
                        double x2 = stod(line.substr(x2Pos + 4, line.find('"', x2Pos + 4) - (x2Pos + 4)));
                        double y2 = stod(line.substr(y2Pos + 4, line.find('"', y2Pos + 4) - (y2Pos + 4)));
                        diagram->addObject(make_shared<Line>(x1, y1, x2, y2, strokeWidth, strokeColor, fillColor));
                    }
                }
                else if (tag == "polygon")
                {
                    size_t pointsPos = line.find("points=");
                    if (pointsPos != string::npos)
                    {
                        string pointsStr = line.substr(pointsPos + 8, line.find('"', pointsPos + 8) - (pointsPos + 8));
                        vector<QPointF> points;
                        size_t start = 0;
                        while (start < pointsStr.length())
                        {
                            size_t commaPos = pointsStr.find(',', start);
                            size_t spacePos = pointsStr.find(' ', commaPos);
                            if (commaPos == string::npos) break;

                            double x = stod(pointsStr.substr(start, commaPos - start));
                            double y = (spacePos != string::npos) ? stod(pointsStr.substr(commaPos + 1, spacePos - commaPos - 1)) : stod(pointsStr.substr(commaPos + 1));
                            points.emplace_back(QPointF(x, y));

                            if (spacePos == string::npos) break;
                            start = spacePos + 1;
                        }
                        double sideLength = sqrt(pow(points[0].x() - points[1].x(), 2) + pow(points[0].y() - points[1].y(), 2));
                        diagram->addObject(make_shared<Polygon>(points.size(), sideLength, points, strokeWidth, strokeColor, fillColor));
                    }
                }
                else if (tag == "text")
                {
                    size_t xPos = line.find("x=");
                    size_t yPos = line.find("y=");
                    size_t contentStart = line.find('>', pos) + 1;
                    size_t contentEnd = line.find('<', contentStart);
                    if (xPos != string::npos && yPos != string::npos && contentStart != string::npos && contentEnd != string::npos)
                    {
                        double x = stod(line.substr(xPos + 3, line.find('"', xPos + 3) - (xPos + 3)));
                        double y = stod(line.substr(yPos + 3, line.find('"', yPos + 3) - (yPos + 3)));
                        string content = line.substr(contentStart, contentEnd - contentStart);
                        size_t fontFamilyPos = line.find("font-family=");
                        size_t fontSizePos = line.find("font-size=");
                        string fontFamily = (fontFamilyPos != string::npos) ? line.substr(fontFamilyPos + 13, line.find('"', fontFamilyPos + 13) - (fontFamilyPos + 13)) : "Arial";
                        int fontSize = (fontSizePos != string::npos) ? stoi(line.substr(fontSizePos + 11, line.find('"', fontSizePos + 11) - (fontSizePos + 11))) : 12;
                        size_t first = content.find_first_not_of(' ');
                        if(first != string::npos)
                        {
                            size_t last = content.find_last_not_of(' ');
                            content = content.substr(first, (last - first + 1));
                        }
                        diagram->addObject(make_shared<Text>(x, y, content, fontFamily, fontSize, strokeWidth, strokeColor, fillColor));
                    }
                }
                else if (tag == "path")
                {
                    size_t dPos = line.find("d=");
                    if (dPos != string::npos)
                    {
                        string dStr = line.substr(dPos + 3, line.find('"', dPos + 3) - (dPos + 3));
                        for(auto c: dStr)
                        {
                            if(c == ',' || c == '\n' || c == '\t')
                                c = ' ';
                        }

                        vector<CubicBezier> beziers;
                        QPointF current(0, 0);
                        QPointF subStart(0, 0);

                        size_t i = 0;
                        while (i < dStr.size())
                        {
                            while (i < dStr.size() && dStr[i] == ' ') i++;
                            if (i >= dStr.size()) break;

                            char cmd = dStr[i++];

                            auto readDouble = [&](double &v) {
                                while (i < dStr.size() && dStr[i] == ' ') i++;
                                size_t start = i;
                                while (i < dStr.size() && dStr[i] != ' ') i++;
                                v = stod(dStr.substr(start, i - start));
                            };

                            if (cmd == 'M')
                            {
                                double x, y;
                                readDouble(x);
                                readDouble(y);
                                current = QPointF(x, y);
                                subStart = current;
                            }

                            else if (cmd == 'L')
                            {
                                double x, y;
                                readDouble(x);
                                readDouble(y);

                                CubicBezier cb;
                                cb.p0 = current;
                                cb.c1 = current;
                                cb.c2 = QPointF(x, y);
                                cb.p1 = QPointF(x, y);

                                beziers.push_back(cb);
                                current = cb.p1;
                            }

                            else if (cmd == 'Q')
                            {
                                double qx, qy, x, y;
                                readDouble(qx);
                                readDouble(qy);
                                readDouble(x);
                                readDouble(y);

                                QPointF Q(qx, qy);
                                QPointF end(x, y);

                                CubicBezier cb;
                                cb.p0 = current;
                                cb.c1 = current + (2.0 / 3.0) * (Q - current);
                                cb.c2 = end + (2.0 / 3.0) * (Q - end);
                                cb.p1 = end;

                                beziers.push_back(cb);
                                current = end;
                            }

                            else if (cmd == 'C')
                            {
                                double x1, y1, x2, y2, x, y;
                                readDouble(x1); readDouble(y1);
                                readDouble(x2); readDouble(y2);
                                readDouble(x);  readDouble(y);

                                CubicBezier cb;
                                cb.p0 = current;
                                cb.c1 = QPointF(x1, y1);
                                cb.c2 = QPointF(x2, y2);
                                cb.p1 = QPointF(x, y);

                                beziers.push_back(cb);
                                current = cb.p1;
                            }

                            else if (cmd == 'Z' || cmd == 'z')
                            {
                                CubicBezier cb;
                                cb.p0 = current;
                                cb.c1 = current;
                                cb.c2 = subStart;
                                cb.p1 = subStart;

                                beziers.push_back(cb);
                                current = subStart;
                            }
                        }

                        diagram->addObject(make_shared<FreeHand>(beziers, strokeWidth, strokeColor, fillColor));
                    }
                }
            }
        }
    }

    file.close();
    return diagram;
}