cmake_minimum_required(VERSION 3.10)
project(SpellcheckerProject)

# Настройка стандарта C++ (для TGUI и STL используем C++20)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Собираем все .cpp файлы ТОЛЬКО из корневой папки (так как подпапок нет)
file(GLOB SOURCES "*.cpp")

# Находим библиотеки SFML и TGUI в Ubuntu
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
find_package(TGUI REQUIRED)

# Создаем исполняемый файл
add_executable(spellchecker_exe ${SOURCES})

# Указываем путь к заголовочным файлам проекта
target_include_directories(spellchecker_exe PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Линкуем библиотеки к нашему исполняемому файлу
target_link_libraries(spellchecker_exe 
    sfml-graphics 
    sfml-window 
    sfml-system 
    tgui
)

