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
