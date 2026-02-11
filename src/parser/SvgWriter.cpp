#include "SvgWriter.hpp"
#include <fstream>
#include <iostream>
using namespace std;

void SvgWriter::writeFile(shared_ptr<Diagram> diagram, const string& filename)
{
    ofstream file(filename);

    if(!file)
    {
        cerr << "Error opening file for writing: " << filename << endl;
        return;
    }

    file << "<svg width=\"" << diagram->getWidth() << "\" height=\"" << diagram->getHeight() << "\">" << endl;
    for(const auto& obj : diagram->getObjects())
    file << obj->toSvgString() << endl;
    file << "</svg>" << endl;
    file.close();
}
