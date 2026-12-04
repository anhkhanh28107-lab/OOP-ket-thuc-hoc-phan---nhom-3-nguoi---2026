#pragma once

#include <stdexcept>
#include <string>

class InvalidPosition : public std::runtime_error {
public:
    explicit InvalidPosition(const std::string& message)
        : std::runtime_error(message) {}
};

class NothingToUndo : public std::runtime_error {
public:
    NothingToUndo()
        : std::runtime_error("Khong co thao tac nao de Undo.") {}
};

class NothingToRedo : public std::runtime_error {
public:
    NothingToRedo()
        : std::runtime_error("Khong co thao tac nao de Redo.") {}
};

class FileIOException : public std::runtime_error {
public:
    explicit FileIOException(const std::string& message)
        : std::runtime_error(message) {}
};

