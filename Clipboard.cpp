#include "Clipboard.h"

#include <stdexcept>

Clipboard::Clipboard(std::size_t maxItems) : maxItems_(maxItems) {
    if (maxItems_ == 0) {
        throw std::invalid_argument("Suc chua Clipboard phai lon hon 0.");
    }
}

void Clipboard::copy(const std::string& text) {
    history_.push_front(text);
    if (history_.size() > maxItems_) {
        history_.pop_back();
    }
}

bool Clipboard::empty() const {
    return history_.empty();
}

const std::string& Clipboard::latest() const {
    if (history_.empty()) {
        throw std::runtime_error("Clipboard dang rong.");
    }
    return history_.front();
}

const std::deque<std::string>& Clipboard::history() const {
    return history_;
}
