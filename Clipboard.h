#pragma once

#include <cstddef>
#include <deque>
#include <string>

class Clipboard {
private:
    std::deque<std::string> history_;
    std::size_t maxItems_;

public:
    explicit Clipboard(std::size_t maxItems = 5);

    void copy(const std::string& text);
    bool empty() const;
    const std::string& latest() const;
    const std::deque<std::string>& history() const;
};
