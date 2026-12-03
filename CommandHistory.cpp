#include "CommandHistory.h"
#include "Exceptions.h"

#include <utility>

void CommandHistory::executeCommand(std::unique_ptr<Command> cmd, Document& doc) {
    cmd->execute(doc); // loi thi khong luu vao ngan xep
    undoStack_.push_back(std::move(cmd));
}

void CommandHistory::undo(Document& doc) {
    if (undoStack_.empty()) {
        throw NothingToUndo();
    }
    undoStack_.back()->undo(doc);
    undoStack_.pop_back();
}

std::size_t CommandHistory::undoCount() const {
    return undoStack_.size();
}
