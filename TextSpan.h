#pragma once

#include "Exceptions.h"

#include <cstddef>
#include <ostream>
#include <string>

class TextSpan {
private:
    std::size_t pos_{0};
    std::size_t length_{0};

public:
    TextSpan() = default;
    TextSpan(std::size_t pos, std::size_t length) : pos_(pos), length_(length) {}

    std::size_t pos() const { return pos_; }
    std::size_t length() const { return length_; }

    void validate(std::size_t docLength) const {
        if (pos_ > docLength || length_ > docLength - pos_) {
            throw InvalidPosition(
                "Vung chon khong hop le [" + std::to_string(pos_) +
                ", do dai " + std::to_string(length_) +
                "] cho van ban dai " + std::to_string(docLength) + ".");
        }
    }

    bool operator==(const TextSpan& other) const {
        return pos_ == other.pos_ && length_ == other.length_;
    }

    bool operator<(const TextSpan& other) const {
        if (pos_ != other.pos_) {
            return pos_ < other.pos_;
        }
        return length_ < other.length_;
    }

    TextSpan operator+(std::size_t extraLength) const {
        return TextSpan{pos_, length_ + extraLength};
    }

    friend std::ostream& operator<<(std::ostream& os, const TextSpan& span) {
        os << "[pos=" << span.pos_ << ", len=" << span.length_ << "]";
        return os;
    }
};
