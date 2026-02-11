#pragma once
#include "../models/Diagram.hpp"

class SvgWriter {
public:
    void writeFile(std::shared_ptr<Diagram> diagram, const std::string& filename);
};