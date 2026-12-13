#pragma once

#include <string>

std::string normalize_spaces(const std::string& text);
std::string squeeze_punctuation(const std::string& text);
std::string fix_word_case(const std::string& word);
std::string fix_case(const std::string& text);
std::string edit_text(const std::string& text);
