#include "ui.hpp"
#include "word_data.hpp"
#include <vector>
#include <iostream>

// Теперь функция принимает и GUI, и наш список слов
void initInterface(tgui::Gui& gui, std::vector<WordProgress>& dictionary) {
    // Используем static, чтобы индекс текущего слова сохранялся между нажатиями кнопок
    static size_t currentWordIndex = 0;

    // Проверяем, чтобы вектор не был пустым, иначе программа упадет
    if (dictionary.empty()) return;

    // 1. Подсказка для пользователя
    auto labelTask = tgui::Label::create("Введите перевод слова:");
    labelTask->setPosition(60, 40);
    labelTask->setTextSize(16);
    gui.add(labelTask);

    // 2. Отображаем текущее слово для проверки
    auto labelWord = tgui::Label::create(dictionary[currentWordIndex].rus_word);
    labelWord->setPosition(60, 70);
    labelWord->setTextSize(24);
    // Делаем текст синим для красоты
    labelWord->getRenderer()->setTextColor(tgui::Color::Blue); 
    gui.add(labelWord);

    // 3. Поле ввода для пользователя
    auto editBox = tgui::EditBox::create();
    editBox->setPosition(60, 130);
    editBox->setSize(550, 40);
    editBox->getRenderer()->setTextColor(tgui::Color::Blue);
    editBox->setTextSize(24);
    editBox->setInputValidator("^[a-zA-Z\\s]*$");
    gui.add(editBox);

    // 4. Текстовое поле для вывода вердикта (Правильно/Ошибка)
    auto labelResult = tgui::Label::create("");
    labelResult->setPosition(60, 250);
    labelResult->setTextSize(18);
    gui.add(labelResult);

    // 5. Кнопка «Проверить»
    auto buttonCheck = tgui::Button::create("Проверить");
    buttonCheck->setPosition(400, 60);
    buttonCheck->setSize(120, 40);

    // Логика по нажатию кнопки
    buttonCheck->onPress([editBox, labelResult, labelWord, &dictionary]() {
        // Извлекаем текст из TGUI и переводим в стандартный std::string
        std::string userInput = editBox->getText().toStdString();

        if (userInput.empty()) {
            labelResult->setText("Вы ничего не ввели!");
            labelResult->getRenderer()->setTextColor(tgui::Color::Black);
            return;
        }

        // Проверяем ответ с помощью STL-строк
        if (userInput == dictionary[currentWordIndex].eng_word) {
            labelResult->setText("Отлично! Всё правильно.");
            labelResult->getRenderer()->setTextColor(tgui::Color::Green);
            
            // Меняем данные в объекте структуры внутри вектора STL
            dictionary[currentWordIndex].rating++;
        } else {
            labelResult->setText("Ошибка! Правильно было: " + dictionary[currentWordIndex].eng_word);
            labelResult->getRenderer()->setTextColor(tgui::Color::Red);
            
            dictionary[currentWordIndex].errorCount++;
            dictionary[currentWordIndex].rating = 1; // Сбрасываем рейтинг
        }

        // Переходим к следующему слову в векторе
        currentWordIndex++;
        
        // Если слова закончились — возвращаемся в начало списка
        if (currentWordIndex >= dictionary.size()) {
            currentWordIndex = 0;
        }

        // Обновляем текст на экране для нового слова и очищаем поле ввода
        labelWord->setText(dictionary[currentWordIndex].rus_word);
        editBox->setText("");
    });

    gui.add(buttonCheck);
}
