#include <SFML/Graphics.hpp>
#include <TGUI/TGUI.hpp>
#include <vector>
#include "word_data.hpp"
#include "ui.hpp"

int main() {
    sf::RenderWindow window({800, 600}, "Spellchecker - Learning Mode");
    tgui::Gui gui(window);

    // Создаем вектор и наполняем его тестовыми объектами структуры WordProgress
    std::vector<WordProgress> dictionary;
    dictionary.push_back({"hello","привет", 0, 5, false});
    dictionary.push_back({"compiler","компирятор", 0, 5, false});
    dictionary.push_back({"library","библиотека", 0, 5, false});

    // Инициализируем интерфейс и передаем туда наш словарь
    initInterface(gui, dictionary);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            gui.handleEvent(event);
        }

        window.clear({240, 240, 240});
        gui.draw();
        window.display();
    }

    return 0;
}
