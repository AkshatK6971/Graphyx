#pragma once
#include "../models/Diagram.hpp"

class SvgParser {
public:
    std::shared_ptr<Diagram> parseFile(const std::string& filename);
};