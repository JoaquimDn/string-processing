#include "chars.h"

namespace {
const std::string kPunctuation = ".,;:!?";
}

bool is_upper(char c) { return c >= 'A' && c <= 'Z'; }
bool is_lower(char c) { return c >= 'a' && c <= 'z'; }
bool is_letter(char c) { return is_upper(c) || is_lower(c); }
bool is_digit(char c) { return c >= '0' && c <= '9'; }
bool is_word_char(char c) { return is_letter(c) || is_digit(c); }

bool is_space(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

bool contains_char(const std::string& s, char c) {
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (s[i] == c) return true;
    }
    return false;
}

bool is_punct(char c) { return contains_char(kPunctuation, c); }

char to_upper(char c) { return is_lower(c) ? static_cast<char>(c - 32) : c; }
char to_lower(char c) { return is_upper(c) ? static_cast<char>(c + 32) : c; }

std::string substring(const std::string& s, std::size_t start, std::size_t end) {
    if (end > s.size()) end = s.size();
    std::string result;
    for (std::size_t i = start; i < end; ++i) result += s[i];
    return result;
}

std::size_t display_width(const std::string& s) {
    std::size_t count = 0;
    for (std::size_t i = 0; i < s.size(); ++i) {
        // байты вида 10xxxxxx — продолжение предыдущего символа
        if ((static_cast<unsigned char>(s[i]) & 0xC0) != 0x80) ++count;
    }
    return count;
}

std::string pad_left(const std::string& s, std::size_t width) {
    std::string result;
    for (std::size_t i = display_width(s); i < width; ++i) result += ' ';
    return result + s;
}

std::string pad_right(const std::string& s, std::size_t width) {
    std::string result = s;
    for (std::size_t i = display_width(s); i < width; ++i) result += ' ';
    return result;
}

std::size_t max_length(const Words& words) {
    std::size_t best = 0;
    for (std::size_t i = 0; i < words.size(); ++i) {
        std::size_t width = display_width(words[i]);
        if (width > best) best = width;
    }
    return best;
}

std::string join_words(const Words& words, const std::string& separator) {
    std::string result;
    for (std::size_t i = 0; i < words.size(); ++i) {
        if (i > 0) result += separator;
        result += words[i];
    }
    return result;
}
