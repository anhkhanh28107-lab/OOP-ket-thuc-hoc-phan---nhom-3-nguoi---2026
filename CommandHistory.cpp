#include "CommandHistory.h"
#include "Exceptions.h"

#include <stdexcept>
#include <utility>

void CommandHistory::executeCommand(std::unique_ptr<Command> cmd, Document& doc) {
    if (!cmd) {
        throw std::invalid_argument("Lenh khong duoc rong (nullptr).");
    }

    cmd->execute(doc);
    undoStack_.push_back(std::move(cmd));
    redoStack_.clear();
}

void CommandHistory::undo(Document& doc) {
    if (undoStack_.empty()) {
        throw NothingToUndo();
    }

    undoStack_.back()->undo(doc);
    redoStack_.push_back(std::move(undoStack_.back()));
    undoStack_.pop_back();
}

void CommandHistory::redo(Document& doc) {
    if (redoStack_.empty()) {
        throw NothingToRedo();
    }

    redoStack_.back()->execute(doc);
    undoStack_.push_back(std::move(redoStack_.back()));
    redoStack_.pop_back();
}

void CommandHistory::clear() {
    undoStack_.clear();
    redoStack_.clear();
}

std::size_t CommandHistory::undoCount() const {
    return undoStack_.size();
}

std::size_t CommandHistory::redoCount() const {
    return redoStack_.size();
}

std::vector<std::string> CommandHistory::listUndoHistory() const {
    std::vector<std::string> items;
    items.reserve(undoStack_.size());
    for (const auto& cmd : undoStack_) {
        items.push_back(cmd->describe());
    }
    return items;
}
