#include "AddObjectCommand.hpp"
AddObjectCommand::AddObjectCommand(std::shared_ptr<Diagram> diag, std::shared_ptr<GraphicObject> obj): diagram(diag), object(obj){}

void AddObjectCommand::execute()
{
    if(diagram && object)
    {
        diagram->addObject(object);
    }
}

void AddObjectCommand::undo()
{
    if(diagram && object)
    {
        diagram->removeObject(object);
    }
}