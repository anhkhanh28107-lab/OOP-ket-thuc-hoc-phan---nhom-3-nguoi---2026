#pragma once

#include "Command.h"
#include "TextSpan.h"

#include <string>

class DeleteCommand : public Command {
private:
    TextSpan span_;
    std::string deletedText_;

public:
    explicit DeleteCommand(TextSpan span);

    void execute(Document& doc) override;
    void undo(Document& doc) override;
    std::string describe() const override;
};
