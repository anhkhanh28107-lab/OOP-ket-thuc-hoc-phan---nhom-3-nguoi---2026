#pragma once

#include "Clipboard.h"
#include "CommandHistory.h"
#include "Document.h"
#include "TextSpan.h"

#include <cstddef>
#include <string>

class Editor {
private:
    Document document_;
    CommandHistory history_;
    Clipboard clipboard_;

public:
    explicit Editor(const std::string& initialText);

    void insertText(std::size_t pos, const std::string& text);
    void deleteText(const TextSpan& span);
    void copy(const TextSpan& span);
    void paste(std::size_t pos);
    void undo();

    const std::string& content() const;
    std::size_t undoCount() const;
};
