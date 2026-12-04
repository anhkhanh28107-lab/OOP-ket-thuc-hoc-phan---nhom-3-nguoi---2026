#pragma once

#include "TextSpan.h"

#include <cstddef>
#include <map>
#include <string>
#include <vector>

class Document {
private:
    std::string content_;

public:
    Document() = default;
    explicit Document(std::string initialText);

    const std::string& content() const;
    std::size_t length() const;

    std::string getSubstring(const TextSpan& span) const;
    void insert(std::size_t pos, const std::string& text);
    std::string erase(const TextSpan& span);
    std::string replace(const TextSpan& span, const std::string& newText);

    std::vector<std::size_t> findAll(const std::string& keyword) const;
    std::map<std::string, int> wordFrequency() const;
    std::size_t countWordsLongerThan(std::size_t minLength) const;

    void saveToFile(const std::string& filePath) const;
    void loadFromFile(const std::string& filePath);
};
