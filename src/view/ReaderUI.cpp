#include "imgui.h"              // Для работы с ImGui (текст, кнопки, окна)
#include "../model/Book.hpp"    // Чтобы программа знала, что такое "Book"

// Если вы создаете функцию отрисовки, она должна выглядеть так:
void RenderReader(const Book& book) {
    ImGui::Begin("E-Book Reader"); // Теперь ImGui:: будет распознан

    if (!book.isLoaded) {
        ImGui::Text("Book is not loaded.");
    } else {
        ImGui::TextColored(ImVec4(0.4f, 0.7f, 1.0f, 1.0f), "Title: %s", book.title.c_str());
        ImGui::Separator();

        // Оптимизированный вывод текста через Clipper
        ImGuiListClipper clipper; 
        clipper.Begin(static_cast<int>(book.paragraphs.size()));
        while (clipper.Step()) {
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++) {
                ImGui::TextWrapped("%s", book.paragraphs[i].c_str());
                ImGui::Spacing();
            }
        }
    }

    ImGui::End();
}
