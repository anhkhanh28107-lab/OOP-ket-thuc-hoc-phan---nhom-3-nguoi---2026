#include "FormatCommand.h"

#include <algorithm>
#include <cctype>
#include <sstream>

FormatCommand::FormatCommand(TextSpan span, FormatType type)
    : span_(span), type_(type) {}

void FormatCommand::execute(Document& doc) {
    originalText_ = doc.getSubstring(span_);
    std::string formatted = originalText_;

    if (type_ == FormatType::Uppercase) {
        std::transform(formatted.begin(), formatted.end(), formatted.begin(),
            [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
    } else {
        std::transform(formatted.begin(), formatted.end(), formatted.begin(),
            [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    }

    doc.replace(span_, formatted);
}

void FormatCommand::undo(Document& doc) {
    doc.replace(span_, originalText_);
}

std::string FormatCommand::describe() const {
    std::ostringstream oss;
    oss << "Format " << (type_ == FormatType::Uppercase ? "UPPER" : "lower")
        << " " << span_;
    return oss.str();
}
