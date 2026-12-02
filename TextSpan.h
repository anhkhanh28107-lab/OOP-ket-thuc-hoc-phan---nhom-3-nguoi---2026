#pragma once

#include <cstddef>

class TextSpan {
private:
    std::size_t pos_;
    std::size_t length_;

public:
    TextSpan(std::size_t pos, std::size_t length) : pos_(pos), length_(length) {}

    std::size_t pos() const { return pos_; }
    std::size_t length() const { return length_; }
};
