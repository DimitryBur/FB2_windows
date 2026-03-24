#pragma once
#include <string>
#include <vector>

struct Book {
    std::string title;
    std::string author;
    std::vector<std::string> paragraphs; // Храним текст по абзацам
    bool isLoaded = false;

    void clear() {
        title.clear();
        author.clear();
        paragraphs.clear();
        isLoaded = false;
    }
};
