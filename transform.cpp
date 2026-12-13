#include "transform.h"

namespace {
const std::string kColumnGap = "  ";
}

Words capitalize_first(const Words& words) {
    Words result;
    for (const std::string& word : words) {
        std::string copy = word;
        if (!copy.empty()) copy[0] = to_upper(copy[0]);
        result.push_back(copy);
    }
    return result;
}

std::vector<std::size_t> word_lengths(const Words& words) {
    std::vector<std::size_t> result;
    for (const std::string& word : words) result.push_back(word.size());
    return result;
}

Words remove_chars(const Words& words, const std::string& chars) {
    Words result;
    for (const std::string& word : words) {
        std::string cleaned;
        for (std::size_t i = 0; i < word.size(); ++i) {
            if (!contains_char(chars, word[i])) cleaned += word[i];
        }
        result.push_back(cleaned);
    }
    return result;
}

// 1 -> a ... 9 -> i; у 0 нет буквы, он остаётся без изменений.
char digit_to_letter(char c) {
    if (is_digit(c) && c != '0') return static_cast<char>('a' + (c - '1'));
    return c;
}

Words digits_to_letters(const Words& words) {
    Words result;
    for (const std::string& word : words) {
        std::string converted;
        for (std::size_t i = 0; i < word.size(); ++i) {
            converted += digit_to_letter(word[i]);
        }
        result.push_back(converted);
    }
    return result;
}

Words move_digits_to_end(const Words& words) {
    Words result;
    for (const std::string& word : words) {
        std::string letters;
        std::string digits;
        for (std::size_t i = 0; i < word.size(); ++i) {
            if (is_digit(word[i])) {
                digits += word[i];
            } else {
                letters += word[i];
            }
        }
        result.push_back(letters + digits);
    }
    return result;
}

// По одной букве в строке, слова разделены пустой строкой.
Words vertical(const Words& words) {
    Words lines;
    for (std::size_t k = 0; k < words.size(); ++k) {
        if (k > 0) lines.push_back("");
        for (std::size_t i = 0; i < words[k].size(); ++i) {
            lines.push_back(std::string(1, words[k][i]));
        }
    }
    return lines;
}

Words columns(const Words& words) {
    Words lines;
    if (words.empty()) return lines;
    std::size_t count = words.size() <= kColumnThreshold ? 2 : 3;
    std::size_t width = max_length(words);
    std::string line;
    for (std::size_t i = 0; i < words.size(); ++i) {
        if (i % count != 0) line += kColumnGap;
        line += pad_left(words[i], width);
        if (i % count == count - 1) {
            lines.push_back(line);
            line.clear();
        }
    }
    if (!line.empty()) lines.push_back(line);
    return lines;
}
