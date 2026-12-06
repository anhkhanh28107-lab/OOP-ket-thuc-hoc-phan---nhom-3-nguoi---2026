#pragma once

#include "Command.h"
#include "TextSpan.h"

#include <string>

enum class FormatType {
    Uppercase,
    Lowercase
};

class FormatCommand : public Command {
private:
    TextSpan span_;
    FormatType type_;
    std::string originalText_;

public:
    FormatCommand(TextSpan span, FormatType type);

    void execute(Document& doc) override;
    void undo(Document& doc) override;
    std::string describe() const override;
};
