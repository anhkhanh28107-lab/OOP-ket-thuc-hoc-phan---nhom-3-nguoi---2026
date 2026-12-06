#include "ReplaceCommand.h"

#include <sstream>
#include <utility>

ReplaceCommand::ReplaceCommand(TextSpan span, std::string newText)
    : span_(span), newText_(std::move(newText)) {}

void ReplaceCommand::execute(Document& doc) {
    oldText_ = doc.replace(span_, newText_);
}

void ReplaceCommand::undo(Document& doc) {
    doc.replace(TextSpan{span_.pos(), newText_.size()}, oldText_);
}

std::string ReplaceCommand::describe() const {
    std::ostringstream oss;
    oss << "Replace " << span_ << " \"" << oldText_ << "\" -> \"" << newText_ << "\"";
    return oss.str();
}
