#pragma once

#include "chars.h"

constexpr std::size_t kMinWords = 1;
constexpr std::size_t kMaxWords = 50;
constexpr std::size_t kMaxWordLength = 10;

std::string read_line(const std::string& prompt);
// Возвращает false, если файл не открылся.
bool read_from_file(const std::string& path, std::string& text);

bool is_valid_word(const std::string& word);
Words validate(const std::string& text, const Words& words);
