#pragma once

#include <string>
#include "error.h"
#include "parser.h"

class Interpreter {
public:
    std::string Run(const std::string&);
};
