#pragma once
#include <memory>
#include "../models/Diagram.hpp"

class Command
{
    public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};