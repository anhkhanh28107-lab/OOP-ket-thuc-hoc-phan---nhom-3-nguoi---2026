#pragma once

#include "Command.h"
#include "Document.h"

#include <cstddef>
#include <memory>
#include <vector>

class CommandHistory {
private:
    std::vector<std::unique_ptr<Command>> undoStack_;

public:
    void executeCommand(std::unique_ptr<Command> cmd, Document& doc);
    void undo(Document& doc);
    std::size_t undoCount() const;
};
