#pragma once

#include "chars.h"

struct WordGroups {
    Words letters;
    Words digits;
    Words mixed;
};

int compare_words(const std::string& a, const std::string& b);
Words sort_words(const Words& words);
Words reversed_words(const Words& words);

bool has_digit(const std::string& word);
bool has_letter(const std::string& word);
bool has_repeated_letter(const std::string& word);
bool first_letter_repeats(const std::string& word);

Words words_without_digits(const Words& words);
Words words_with_repeated_letters(const Words& words);
Words words_with_first_letter_repeated(const Words& words);
WordGroups group_by_content(const Words& words);
