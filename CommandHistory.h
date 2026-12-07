#pragma once

#include "Command.h"
#include "Document.h"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class CommandHistory {
private:
    // Container da hinh quan ly quyen so huu bang RAII (Rule of Zero)
    std::vector<std::unique_ptr<Command>> undoStack_;
    std::vector<std::unique_ptr<Command>> redoStack_;

public:
    void executeCommand(std::unique_ptr<Command> cmd, Document& doc);
    void undo(Document& doc);
    void redo(Document& doc);
    void clear();

    std::size_t undoCount() const;
    std::size_t redoCount() const;
    std::vector<std::string> listUndoHistory() const;
};
