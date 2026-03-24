#include "Book.hpp"
#include "pugixml.hpp"
#include <iostream>

class FB2Parser {
public:
    static Book LoadFromFile(const std::string& filePath) {
        Book book;
        pugi::xml_document doc;
        
        // Загружаем файл. FB2 обычно в UTF-8.
        pugi::xml_parse_result result = doc.load_file(filePath.c_str());

        if (!result) {
            std::cerr << "Error: Could not parse FB2 file: " << result.description() << std::endl;
            return book;
        }

        // 1. Извлекаем метаданные
        pugi::xml_node root = doc.child("FictionBook");
        pugi::xml_node titleInfo = root.child("description").child("title-info");
        
        if (titleInfo) {
            book.title = titleInfo.child("book-title").text().as_string();
            
            pugi::xml_node authorNode = titleInfo.child("author");
            std::string firstName = authorNode.child("first-name").text().as_string();
            std::string lastName = authorNode.child("last-name").text().as_string();
            book.author = firstName + (firstName.empty() ? "" : " ") + lastName;
        }

        // 2. Извлекаем текст
    for (pugi::xml_node body = root.child("body"); body; body = body.next_sibling("body")) {
    // Получаем набор узлов через XPath
    pugi::xpath_node_set paragraphs = body.select_nodes(".//p");
    
    // Итерируемся по набору xpath_node
    for (const pugi::xpath_node& xpath_item : paragraphs) {
        // КЛЮЧЕВОЙ МОМЕНТ: извлекаем xml_node из xpath_node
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
};
