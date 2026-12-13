#include "search.h"

namespace {
constexpr std::size_t kAlphabetSize = 256;
}

Positions naive_search(const std::string& text, const std::string& pattern) {
    Positions positions;
    const std::size_t n = text.size();
    const std::size_t m = pattern.size();
    if (m == 0 || m > n) return positions;
    for (std::size_t s = 0; s + m <= n; ++s) {
        std::size_t j = 0;
        while (j < m && text[s + j] == pattern[j]) ++j;
        if (j == m) positions.push_back(s);
    }
    return positions;
}

std::vector<std::size_t> prefix_function(const std::string& pattern) {
    const std::size_t m = pattern.size();
    std::vector<std::size_t> pi(m, 0);
    std::size_t k = 0;
    for (std::size_t i = 1; i < m; ++i) {
        while (k > 0 && pattern[i] != pattern[k]) k = pi[k - 1];
        if (pattern[i] == pattern[k]) ++k;
        pi[i] = k;
    }
    return pi;
}

Positions kmp_search(const std::string& text, const std::string& pattern) {
    Positions positions;
    const std::size_t m = pattern.size();
    if (m == 0 || m > text.size()) return positions;
    std::vector<std::size_t> pi = prefix_function(pattern);
    std::size_t k = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        while (k > 0 && text[i] != pattern[k]) k = pi[k - 1];
        if (text[i] == pattern[k]) ++k;
        if (k == m) {
            positions.push_back(i + 1 - m);
            k = pi[k - 1];
        }
    }
    return positions;
}

// Последняя позиция каждого символа в образце; -1, если его нет.
std::vector<int> bad_character_table(const std::string& pattern) {
    std::vector<int> last(kAlphabetSize, -1);
    for (std::size_t i = 0; i < pattern.size(); ++i) {
        last[static_cast<unsigned char>(pattern[i])] = static_cast<int>(i);
    }
    return last;
}

// shift[j] — сдвиг при несовпадении в позиции j - 1.
std::vector<std::size_t> good_suffix_table(const std::string& pattern) {
    const std::size_t m = pattern.size();
    std::vector<std::size_t> shift(m + 1, 0);
    std::vector<std::size_t> border(m + 1, 0);

    std::size_t i = m;
    std::size_t j = m + 1;
    border[i] = j;
    while (i > 0) {
        while (j <= m && pattern[i - 1] != pattern[j - 1]) {
            if (shift[j] == 0) shift[j] = j - i;
            j = border[j];
        }
        --i;
        --j;
        border[i] = j;
    }

    j = border[0];
    for (i = 0; i <= m; ++i) {
        if (shift[i] == 0) shift[i] = j;
        if (i == j) j = border[j];
    }
    return shift;
}

Positions boyer_moore_search(const std::string& text, const std::string& pattern) {
    Positions positions;
    const std::size_t n = text.size();
    const std::size_t m = pattern.size();
    if (m == 0 || m > n) return positions;

    std::vector<int> last = bad_character_table(pattern);
    std::vector<std::size_t> shift = good_suffix_table(pattern);

    std::size_t s = 0;
    while (s + m <= n) {
        int j = static_cast<int>(m) - 1;
        while (j >= 0 && pattern[j] == text[s + j]) --j;
        if (j < 0) {
            positions.push_back(s);
            s += shift[0];
        } else {
            int bad_char = j - last[static_cast<unsigned char>(text[s + j])];
            std::size_t good_suffix = shift[j + 1];
            s += bad_char > static_cast<int>(good_suffix)
                     ? static_cast<std::size_t>(bad_char)
                     : good_suffix;
        }
    }
    return positions;
}

const Algorithm kAlgorithms[] = {
    {"Линейный", naive_search},
    {"КМП", kmp_search},
    {"Бойер-Мур", boyer_moore_search},
};
const std::size_t kAlgorithmCount = sizeof(kAlgorithms) / sizeof(kAlgorithms[0]);
