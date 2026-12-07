#include "Editor.h"
#include "CommandFactory.h"

#include <utility>

Editor::Editor(std::string initialText) : document_(std::move(initialText)) {}

void Editor::insertText(std::size_t pos, const std::string& text) {
    auto cmd = CommandFactory::createInsert(pos, text);
    history_.executeCommand(std::move(cmd), document_);
}

void Editor::deleteText(const TextSpan& span) {
    auto cmd = CommandFactory::createDelete(span);
    history_.executeCommand(std::move(cmd), document_);
}

void Editor::replaceText(const TextSpan& span, const std::string& newText) {
    auto cmd = CommandFactory::createReplace(span, newText);
    history_.executeCommand(std::move(cmd), document_);
}

void Editor::formatText(const TextSpan& span, FormatType type) {
    auto cmd = CommandFactory::createFormat(span, type);
    history_.executeCommand(std::move(cmd), document_);
}

void Editor::copy(const TextSpan& span) {
    std::string selected = document_.getSubstring(span);
    clipboard_.copy(selected);
}

void Editor::paste(std::size_t pos) {
    insertText(pos, clipboard_.latest());
}

void Editor::undo() {
    history_.undo(document_);
}

void Editor::redo() {
    history_.redo(document_);
}

std::vector<std::size_t> Editor::search(const std::string& keyword) const {
    return document_.findAll(keyword);
}

std::map<std::string, int> Editor::wordFrequency() const {
    return document_.wordFrequency();
}

std::size_t Editor::countWordsLongerThan(std::size_t minLength) const {
    return document_.countWordsLongerThan(minLength);
}

void Editor::saveToFile(const std::string& filePath) const {
    document_.saveToFile(filePath);
}

void Editor::loadFromFile(const std::string& filePath) {
    // Tai file thanh cong roi moi xoa lich su Undo/Redo
    document_.loadFromFile(filePath);
    history_.clear();
}

const std::string& Editor::content() const {
    return document_.content();
}

std::size_t Editor::length() const {
    return document_.length();
}

const Clipboard& Editor::clipboard() const {
    return clipboard_;
}

const CommandHistory& Editor::history() const {
    return history_;
}
