#pragma once
#include "Command.hpp"
#include <stack>

class UndoRedoStack
{
    private:
    std::stack<std::unique_ptr<class Command>> undoStack;
    std::stack<std::unique_ptr<class Command>> redoStack;

    public:
    UndoRedoStack();
    ~UndoRedoStack() = default;
    void execute(std::unique_ptr<Command> command);
    void undo();
    void redo();
};