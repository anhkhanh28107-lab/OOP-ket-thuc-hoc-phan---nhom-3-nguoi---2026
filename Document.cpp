#include "Document.h"
#include "Exceptions.h"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <utility>

Document::Document(std::string initialText) : content_(std::move(initialText)) {}

const std::string& Document::content() const {
    return content_;
}

std::size_t Document::length() const {
    return content_.size();
}

std::string Document::getSubstring(const TextSpan& span) const {
    span.validate(content_.size());
    return content_.substr(span.pos(), span.length());
}

void Document::insert(std::size_t pos, const std::string& text) {
    if (pos > content_.size()) {
        throw InvalidPosition(
            "Vi tri chen khong hop le: " + std::to_string(pos) +
            " (do dai van ban: " + std::to_string(content_.size()) + ").");
    }
    content_.insert(pos, text);
}

std::string Document::erase(const TextSpan& span) {
    span.validate(content_.size());
    std::string removed = content_.substr(span.pos(), span.length());
    content_.erase(span.pos(), span.length());
    return removed;
}

std::string Document::replace(const TextSpan& span, const std::string& newText) {
    span.validate(content_.size());
    std::string oldText = content_.substr(span.pos(), span.length());
    content_.replace(span.pos(), span.length(), newText);
    return oldText;
}

std::vector<std::size_t> Document::findAll(const std::string& keyword) const {
    std::vector<std::size_t> positions;
    if (keyword.empty()) {
        return positions;
    }

    std::size_t pos = content_.find(keyword, 0);
    while (pos != std::string::npos) {
        positions.push_back(pos);
        pos = content_.find(keyword, pos + 1);
    }
    return positions;
}

std::map<std::string, int> Document::wordFrequency() const {
    std::map<std::string, int> freq;
    std::istringstream iss(content_);
    std::string word;
    while (iss >> word) {
        ++freq[word];
    }
    return freq;
}

std::size_t Document::countWordsLongerThan(std::size_t minLength) const {
    std::vector<std::string> words;
    std::istringstream iss(content_);
    std::string word;
    while (iss >> word) {
        words.push_back(word);
    }

    auto count = std::count_if(words.begin(), words.end(),
        [minLength](const std::string& w) {
            return w.size() > minLength;
        });
    return static_cast<std::size_t>(count);
}

void Document::saveToFile(const std::string& filePath) const {
    std::ofstream out(filePath);
    if (!out) {
        throw FileIOException("Khong the mo file de ghi: " + filePath);
    }
    out << content_;
    if (!out) {
        throw FileIOException("Loi trong qua trinh ghi file: " + filePath);
    }
}

void Document::loadFromFile(const std::string& filePath) {
    std::ifstream in(filePath);
    if (!in) {
        throw FileIOException("Khong the mo file de doc: " + filePath);
    }

    std::ostringstream buffer;
    buffer << in.rdbuf();
    if (in.bad()) {
        throw FileIOException("Loi trong qua trinh doc file: " + filePath);
    }
    content_ = buffer.str();
}
