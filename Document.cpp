#include "Document.h"
#include "Exceptions.h"

Document::Document(const std::string& initialText) : content_(initialText) {}

const std::string& Document::content() const {
    return content_;
}

std::string Document::getSubstring(const TextSpan& span) const {
    if (span.pos() > content_.size() || span.length() > content_.size() - span.pos()) {
        throw InvalidPosition("Vung chon khong hop le.");
    }
    return content_.substr(span.pos(), span.length());
}

void Document::insert(std::size_t pos, const std::string& text) {
    if (pos > content_.size()) {
        throw InvalidPosition("Vi tri chen khong hop le.");
    }
    content_.insert(pos, text);
}

std::string Document::erase(const TextSpan& span) {
    std::string removed = getSubstring(span); // kiem tra truoc khi xoa
    content_.erase(span.pos(), span.length());
    return removed;
}
