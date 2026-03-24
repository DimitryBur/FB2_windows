#pragma once
#include "Book.hpp"
#include <string>

class FB2Parser {
public:
    static Book LoadFromFile(const std::string& filePath);
};
