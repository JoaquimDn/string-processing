#include "editing.h"

#include "chars.h"

// Схлопывает пробелы, убирает их по краям и перед знаками препинания.
std::string normalize_spaces(const std::string& text) {
    std::string result;
    bool pending_space = false;
    for (std::size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        if (is_space(c)) {
            pending_space = true;
            continue;
        }
        if (pending_space && !result.empty() && !is_punct(c)) result += ' ';
        pending_space = false;
        result += c;
    }
    return result;
}

namespace {

bool is_ellipsis(const std::string& text, std::size_t start) {
    return start + 2 < text.size() && text[start] == '.' &&
           text[start + 1] == '.' && text[start + 2] == '.';
}

}  // namespace

// Группа подряд идущих знаков заменяется одним; ровно "..." остаётся.
std::string squeeze_punctuation(const std::string& text) {
    std::string result;
    std::size_t i = 0;
    const std::size_t n = text.size();
    while (i < n) {
        char c = text[i];
        if (!is_punct(c)) {
            result += c;
            ++i;
            continue;
        }
        std::size_t j = i;
        while (j < n && is_punct(text[j])) ++j;
        if (j - i == 3 && is_ellipsis(text, i)) {
            result += "...";
        } else {
            result += c;
        }
        i = j;
    }
    return result;
}

std::string fix_word_case(const std::string& word) {
    if (word.empty() || !is_lower(word[0])) return word;
    std::string result(1, to_upper(word[0]));
    for (std::size_t i = 1; i < word.size(); ++i) result += to_lower(word[i]);
    return result;
}

std::string fix_case(const std::string& text) {
    std::string result;
    std::string current;
    for (std::size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        if (is_word_char(c)) {
            current += c;
        } else {
            result += fix_word_case(current);
            result += c;
            current.clear();
        }
    }
    return result + fix_word_case(current);
}

std::string edit_text(const std::string& text) {
    return fix_case(squeeze_punctuation(normalize_spaces(text)));
}
