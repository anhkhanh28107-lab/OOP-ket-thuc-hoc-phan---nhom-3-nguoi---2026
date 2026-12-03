#pragma once
#include "Command.h"
#include <cstddef>
#include "Document.h"
#include <string>

class InsertCommand : public Command {
private:
    std::size_t pos_;
    std::string text_;
public:
    InsertCommand(std::size_t pos, const std::string& text);

    void execute(Document& doc) override;
    void undo(Document& doc) override;
};
