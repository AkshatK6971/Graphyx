#include "DeleteObjectCommand.hpp"

DeleteObjectCommand::DeleteObjectCommand(std::shared_ptr<Diagram> diag, std::shared_ptr<GraphicObject> obj): diagram(diag), object(obj){}

void DeleteObjectCommand::execute()
{
    if (diagram && object) {
        diagram->removeObject(object);
    }
}

void DeleteObjectCommand::undo()
{
    if (diagram && object) {
        diagram->addObject(object);
    }
}