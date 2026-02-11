#pragma once
#include "Command.hpp"

class DeleteObjectCommand: public Command
{
    private:
    std::shared_ptr<Diagram> diagram;
    std::shared_ptr<GraphicObject> object;

    public:
    DeleteObjectCommand(std::shared_ptr<Diagram> diag, std::shared_ptr<GraphicObject> obj);
    void execute() override;
    void undo() override;
};