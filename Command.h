#pragma once

#include "Document.h"

#include <string>

class Command {
public:
    virtual ~Command() = default; 

    virtual void execute(Document& doc) = 0;
    virtual void undo(Document& doc) = 0;
    virtual std::string describe() const = 0;
};
