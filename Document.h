#pragma once

#include "TextSpan.h"

#include <cstddef>
#include <string>

class Document 
{
private:
    std::string content_;

public:
    Document() = default;
    explicit Document(const std::string& initialText);

    const std::string& content() const;
    std::string getSubstring(const TextSpan& span) const;
    void insert(std::size_t pos, const std::string& text);
    std::string erase(const TextSpan& span);
};
