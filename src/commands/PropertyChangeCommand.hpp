#pragma once
#include "Command.hpp"

class PropertyChangeCommand : public Command 
{
    private:
    std::function<void()> undoAction;
    std::function<void()> redoAction;

    public:
    std::string description;
    PropertyChangeCommand(std::function<void()> undo, std::function<void()> redo, std::string description);
    void execute() override;
    void undo() override;
};