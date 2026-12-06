#pragma once

#include "Command.h"
#include "TextSpan.h"

#include <string>

class ReplaceCommand : public Command {
private:
    TextSpan span_;
    std::string newText_;
    std::string oldText_;

public:
    ReplaceCommand(TextSpan span, std::string newText);

    void execute(Document& doc) override;
    void undo(Document& doc) override;
    std::string describe() const override;
};
