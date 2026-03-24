#include "FB2Parser.hpp"
#include "pugixml.hpp"
#include <iostream>

// РЕАЛИЗАЦИЯ метода (без слова class и фигурных скобок класса)
Book FB2Parser::LoadFromFile(const std::string& filePath) {
    Book book;
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(filePath.c_str(), pugi::parse_default, pugi::encoding_auto);

    if (!result) {
        std::cerr << "Error: Could not parse FB2 file: " << result.description() << std::endl;
        return book;
    }

    pugi::xml_node root = doc.child("FictionBook");
    pugi::xml_node titleInfo = root.child("description").child("title-info");
    
    if (titleInfo) {
        book.title = titleInfo.child("book-title").text().as_string();
        pugi::xml_node authorNode = titleInfo.child("author");
        std::string firstName = authorNode.child("first-name").text().as_string();
        std::string lastName = authorNode.child("last-name").text().as_string();
        book.author = firstName + (firstName.empty() ? "" : " ") + lastName;
    }

    for (pugi::xml_node body = root.child("body"); body; body = body.next_sibling("body")) {
        pugi::xpath_node_set paragraphs = body.select_nodes(".//p");
        for (const pugi::xpath_node& xpath_item : paragraphs) {
            pugi::xml_node p = xpath_item.node(); 
            const char* text = p.text().as_string();
            if (text && text[0] != '\0') {
                book.paragraphs.push_back(text);
            }
        }
    }

    book.isLoaded = !book.paragraphs.empty();
    return book;
}
