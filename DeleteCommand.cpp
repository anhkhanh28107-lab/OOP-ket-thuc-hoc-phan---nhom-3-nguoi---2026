#include "DeleteCommand.h"

#include <sstream>

DeleteCommand::DeleteCommand(TextSpan span) : span_(span) {}

void DeleteCommand::execute(Document& doc) {
    deletedText_ = doc.erase(span_);
}

void DeleteCommand::undo(Document& doc) {
    doc.insert(span_.pos(), deletedText_);
}

std::string DeleteCommand::describe() const {
    std::ostringstream oss;
    oss << "Delete " << span_ << " (\"" << deletedText_ << "\")";
    return oss.str();
}
