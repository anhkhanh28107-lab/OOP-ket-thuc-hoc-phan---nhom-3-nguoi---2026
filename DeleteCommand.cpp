#include "DeleteCommand.h"

DeleteCommand::DeleteCommand(const TextSpan& span) : span_(span) {}

void DeleteCommand::execute(Document& doc) {
    deletedText_ = doc.erase(span_);
}

void DeleteCommand::undo(Document& doc) {
    doc.insert(span_.pos(), deletedText_);
}
