#pragma once
#include "Command.h"
#include "Document.h"
#include <string>

class InsertCommand : public Command {
    Document& doc;
    int pos;
    std::string text;
public:
    InsertCommand(Document& d, int p, const std::string& t);
    void execute() override;
    void undo() override;
};
