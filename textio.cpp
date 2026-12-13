#include "textio.h"

#include <fstream>
#include <iostream>

std::string read_line(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

bool read_from_file(const std::string& path, std::string& text) {
    std::ifstream in(path);
    if (!in) return false;
    text.clear();
    char c;
    while (in.get(c)) {
        text += (c == '\n' || c == '\r') ? ' ' : c;
    }
    return true;
}

bool is_valid_word(const std::string& word) {
    if (word.empty() || word.size() > kMaxWordLength) return false;
    for (std::size_t i = 0; i < word.size(); ++i) {
        if (!is_lower(word[i]) && !is_digit(word[i])) return false;
    }
    return true;
}

namespace {

char last_visible_char(const std::string& text) {
    int i = static_cast<int>(text.size()) - 1;
    while (i >= 0 && is_space(text[i])) --i;
    return i < 0 ? '\0' : text[i];
}

}  // namespace

Words validate(const std::string& text, const Words& words) {
    Words problems;
    if (words.size() < kMinWords || words.size() > kMaxWords) {
        problems.push_back(std::to_string(words.size()) + " слов (ожидается " +
                           std::to_string(kMinWords) + ".." +
                           std::to_string(kMaxWords) + ")");
    }
    for (std::size_t i = 0; i < words.size(); ++i) {
        if (!is_valid_word(words[i])) {
            problems.push_back("слово не по формату: " + words[i]);
        }
    }
    if (last_visible_char(text) != '.') {
        problems.push_back("последовательность не заканчивается точкой");
    }
    return problems;
}
