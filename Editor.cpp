#include "Editor.h"
#include "DeleteCommand.h"
#include "InsertCommand.h"

#include <memory>

Editor::Editor(const std::string& initialText) : document_(initialText) {}

void Editor::insertText(std::size_t pos, const std::string& text) {
    history_.executeCommand(std::make_unique<InsertCommand>(pos, text), document_);
}

void Editor::deleteText(const TextSpan& span) {
    history_.executeCommand(std::make_unique<DeleteCommand>(span), document_);
}

void Editor::copy(const TextSpan& span) {
    clipboard_.copy(document_.getSubstring(span));
}

void Editor::paste(std::size_t pos) {
    insertText(pos, clipboard_.latest());
}

void Editor::undo() {
    history_.undo(document_);
}

const std::string& Editor::content() const {
    return document_.content();
}

std::size_t Editor::undoCount() const {
    return history_.undoCount();
}
