#include "InsertCommand.h"

InsertCommand::InsertCommand(std::size_t pos, const std::string& text)
    : pos_(pos), text_(text) {}

void InsertCommand::execute(Document& doc) {
    doc.insert(pos_, text_);
}

void InsertCommand::undo(Document& doc) {
    doc.erase(TextSpan(pos_, text_.size()));
}
