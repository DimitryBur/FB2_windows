#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#include <string>
#include <iostream>

#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

// Наши заголовки (убедитесь, что они созданы как .hpp)
#include "model/Book.hpp"
#include "model/FB2Parser.hpp"
#include "view/ReaderUI.hpp"

// Исправленная функция выбора файла
std::string OpenFileDialog() {
    OPENFILENAMEA ofn;
    char szFile[MAX_PATH] = { 0 };
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile);
    ofn.lpstrFilter = "FB2 Books (*.fb2)\0*.fb2\0All Files (*.*)\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = NULL;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = NULL;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetOpenFileNameA(&ofn)) {
        return std::string(szFile);
    }
    return "";
}

int main() {
    // 1. Инициализация графического окна (GLFW)
    if (!glfwInit()) return 1;

    // Настройка версии OpenGL (3.3 Core Profile наиболее стабильна)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "C++ FB2 Reader", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // V-Sync

    // 2. Инициализация ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // Настройка темы (Темная)
    ImGui::StyleColorsDark();

    // Загрузка шрифта с кириллицей
    // Если путь "C:\\Windows\\Fonts\\arial.ttf" не сработает, ImGui использует дефолтный шрифт (но без кириллицы)
    ImFont* font = io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\arial.ttf", 20.0f, NULL, io.Fonts->GetGlyphRangesCyrillic());
    if (font == NULL) {
        // Если Arial недоступен, можно попробовать другой или оставить стандартный
        std::cerr << "Warning: Could not load Cyrillic font!" << std::endl;
    }

    // Инициализация бэкендов
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    // Состояние приложения
    Book currentBook;

    // 3. Основной цикл
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // Старт кадра ImGui
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // --- ЛОГИКА ИНТЕРФЕЙСА ---

        // Главное меню
        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Open FB2 Book...", "Ctrl+O")) {
                    std::string path = OpenFileDialog();
                    if (!path.empty()) {
                        // Загружаем книгу через наш парсер
                        currentBook = FB2Parser::LoadFromFile(path);
                    }
                }
                ImGui::Separator();
                if (ImGui::MenuItem("Exit", "Alt+F4")) {
                    glfwSetWindowShouldClose(window, true);
                }
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        // Отрисовка контента книги (из ReaderUI.cpp)
        // Мы вызываем её каждый кадр, она сама решит, что рисовать
        RenderReader(currentBook);

        // --- РЕНДЕРИНГ ---
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.15f, 0.15f, 0.15f, 1.0f); // Цвет фона окна
        glClear(GL_COLOR_BUFFER_BIT);
        
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    // 4. Очистка
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
