#include "UndoRedoStack.hpp"
UndoRedoStack::UndoRedoStack(): undoStack(), redoStack(){}

void UndoRedoStack::execute(std::unique_ptr<Command> command)
{
    command->execute();
    undoStack.push(std::move(command));
    while (!redoStack.empty())
    {
        redoStack.pop();
    }
}

void UndoRedoStack::undo()
{
    if (undoStack.empty()) return;
    std::unique_ptr<Command> command = std::move(undoStack.top());
    undoStack.pop();
    command->undo();
    redoStack.push(std::move(command));
}

void UndoRedoStack::redo()
{
    if (redoStack.empty()) return;
    std::unique_ptr<Command> command = std::move(redoStack.top());
    redoStack.pop();
    command->execute();
    undoStack.push(std::move(command));
}