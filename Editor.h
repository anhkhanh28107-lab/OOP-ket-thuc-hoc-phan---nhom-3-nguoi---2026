#pragma once

#include "Clipboard.h"
#include "CommandHistory.h"
#include "Document.h"
#include "FormatCommand.h"
#include "TextSpan.h"

#include <cstddef>
#include <map>
#include <string>
#include <vector>

class Editor {
private:
    Document document_;
    CommandHistory history_;
    Clipboard clipboard_;

public:
    Editor() = default;
    explicit Editor(std::string initialText);

    void insertText(std::size_t pos, const std::string& text);
    void deleteText(const TextSpan& span);
    void replaceText(const TextSpan& span, const std::string& newText);
    void formatText(const TextSpan& span, FormatType type);

    void copy(const TextSpan& span);
    void paste(std::size_t pos);

    void undo();
    void redo();

    std::vector<std::size_t> search(const std::string& keyword) const;
    std::map<std::string, int> wordFrequency() const;
    std::size_t countWordsLongerThan(std::size_t minLength) const;

    void saveToFile(const std::string& filePath) const;
    void loadFromFile(const std::string& filePath);

    const std::string& content() const;
    std::size_t length() const;
    const Clipboard& clipboard() const;
    const CommandHistory& history() const;
};
