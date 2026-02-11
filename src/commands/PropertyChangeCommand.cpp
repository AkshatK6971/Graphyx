#include "PropertyChangeCommand.hpp"

PropertyChangeCommand::PropertyChangeCommand(std::function<void()> undo, std::function<void()> redo, std::string description)
    : undoAction(undo), redoAction(redo), description(description) {}

void PropertyChangeCommand::execute()
{
    redoAction();
}

void PropertyChangeCommand::undo() 
{
    undoAction();
}