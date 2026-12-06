#include "InsertCommand.h"
#include "TextSpan.h"

#include <utility>

InsertCommand::InsertCommand(std::size_t pos, std::string text)
    : pos_(pos), text_(std::move(text)) {}

void InsertCommand::execute(Document& doc) {
    doc.insert(pos_, text_);
}

void InsertCommand::undo(Document& doc) {
    doc.erase(TextSpan{pos_, text_.size()});
}

std::string InsertCommand::describe() const {
    return "Insert \"" + text_ + "\" tai vi tri " + std::to_string(pos_);
}
