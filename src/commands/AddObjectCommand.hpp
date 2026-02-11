#pragma once
#include "Command.hpp"
#include "../models/Diagram.hpp"
#include <memory>

class AddObjectCommand : public Command
{
    private:
    std::shared_ptr<Diagram> diagram;
    std::shared_ptr<GraphicObject> object;

    public:
    AddObjectCommand(std::shared_ptr<Diagram> diag, std::shared_ptr<GraphicObject> obj);
    ~AddObjectCommand() override = default;
    void execute() override;
    void undo() override;
};