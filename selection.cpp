#include "selection.h"

// < 0, если a идёт раньше b; 0, если равны; > 0, если позже.
// Регистр не учитывается только для латиницы (to_lower меняет лишь A–Z):
// остальные байты, в том числе кириллица в UTF-8, сравниваются как есть.
int compare_words(const std::string& a, const std::string& b) {
    std::size_t n = a.size() < b.size() ? a.size() : b.size();
    for (std::size_t i = 0; i < n; ++i) {
        int ca = to_lower(a[i]);
        int cb = to_lower(b[i]);
        if (ca != cb) return ca - cb;
    }
    return static_cast<int>(a.size()) - static_cast<int>(b.size());
}

// Сортировка вставками.
Words sort_words(const Words& words) {
    Words result = words;
    for (std::size_t i = 1; i < result.size(); ++i) {
        std::string key = result[i];
        int j = static_cast<int>(i) - 1;
        while (j >= 0 && compare_words(result[j], key) > 0) {
            result[j + 1] = result[j];
            --j;
        }
        result[j + 1] = key;
    }
    return result;
}

Words reversed_words(const Words& words) {
    Words result;
    for (int i = static_cast<int>(words.size()) - 1; i >= 0; --i) {
        result.push_back(words[i]);
    }
    return result;
}

bool has_digit(const std::string& word) {
    for (std::size_t i = 0; i < word.size(); ++i) {
        if (is_digit(word[i])) return true;
    }
    return false;
}

bool has_letter(const std::string& word) {
    for (std::size_t i = 0; i < word.size(); ++i) {
        if (is_letter(word[i])) return true;
    }
    return false;
}

bool has_repeated_letter(const std::string& word) {
    for (std::size_t i = 0; i < word.size(); ++i) {
        if (!is_letter(word[i])) continue;
        for (std::size_t j = i + 1; j < word.size(); ++j) {
            if (to_lower(word[j]) == to_lower(word[i])) return true;
        }
    }
    return false;
}

bool first_letter_repeats(const std::string& word) {
    if (word.empty() || !is_letter(word[0])) return false;
    char first = to_lower(word[0]);
    for (std::size_t i = 1; i < word.size(); ++i) {
        if (to_lower(word[i]) == first) return true;
    }
    return false;
}

Words words_without_digits(const Words& words) {
    Words result;
    for (const std::string& word : words) {
        if (!has_digit(word)) result.push_back(word);
    }
    return result;
}

Words words_with_repeated_letters(const Words& words) {
    Words result;
    for (const std::string& word : words) {
        if (has_repeated_letter(word)) result.push_back(word);
    }
    return result;
}

Words words_with_first_letter_repeated(const Words& words) {
    Words result;
    for (const std::string& word : words) {
        if (first_letter_repeats(word)) result.push_back(word);
    }
    return result;
}

WordGroups group_by_content(const Words& words) {
    WordGroups groups;
    for (const std::string& word : words) {
        bool d = has_digit(word);
        bool l = has_letter(word);
        if (l && !d) {
            groups.letters.push_back(word);
        } else if (d && !l) {
            groups.digits.push_back(word);
        } else {
            groups.mixed.push_back(word);
        }
    }
    return groups;
}
