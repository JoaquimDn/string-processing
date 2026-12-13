#pragma once

#include <cstddef>
#include <string>
#include <vector>

using Words = std::vector<std::string>;

bool is_upper(char c);
bool is_lower(char c);
bool is_letter(char c);
bool is_digit(char c);
bool is_word_char(char c);
bool is_space(char c);
bool is_punct(char c);
bool contains_char(const std::string& s, char c);

char to_upper(char c);
char to_lower(char c);

// Символы с индексами [start, end). Границы обрезаются по длине строки,
// поэтому выход за пределы s невозможен; при start >= end — пустая строка.
std::string substring(const std::string& s, std::size_t start, std::size_t end);
// Ширина в символах: в UTF-8 русская буква занимает 2 байта, а size() считает байты.
std::size_t display_width(const std::string& s);
std::string pad_left(const std::string& s, std::size_t width);
std::string pad_right(const std::string& s, std::size_t width);
// Наибольшая длина слова в символах (через display_width), а не в байтах:
// так же считает ширину pad_left, поэтому колонки выравниваются одинаково.
std::size_t max_length(const Words& words);
std::string join_words(const Words& words, const std::string& separator);
