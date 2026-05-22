#pragma once
#include <string>

struct WordProgress {
    std::string eng_word;
    std::string rus_word;
    int errorCount = 0;
    int rating = 5;
    bool isLearned = false;
};
