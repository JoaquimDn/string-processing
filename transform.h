#pragma once

#include "chars.h"

constexpr std::size_t kColumnThreshold = 10;  // до 10 слов — 2 колонки, больше — 3

Words capitalize_first(const Words& words);
std::vector<std::size_t> word_lengths(const Words& words);
Words remove_chars(const Words& words, const std::string& chars);
char digit_to_letter(char c);
Words digits_to_letters(const Words& words);
Words move_digits_to_end(const Words& words);
Words vertical(const Words& words);
Words columns(const Words& words);
