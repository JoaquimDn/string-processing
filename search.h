#pragma once

#include <string>
#include <vector>

using Positions = std::vector<std::size_t>;
using SearchFunction = Positions (*)(const std::string&, const std::string&);

struct Algorithm {
    const char* name;
    SearchFunction run;
};

// Контракт для всех трёх алгоритмов: возвращаются позиции всех вхождений
// (в том числе перекрывающихся) по возрастанию; пустой образец или образец
// длиннее текста дают пустой результат. Результаты трёх функций совпадают.
Positions naive_search(const std::string& text, const std::string& pattern);

std::vector<std::size_t> prefix_function(const std::string& pattern);
Positions kmp_search(const std::string& text, const std::string& pattern);

std::vector<int> bad_character_table(const std::string& pattern);
std::vector<std::size_t> good_suffix_table(const std::string& pattern);
Positions boyer_moore_search(const std::string& text, const std::string& pattern);

extern const Algorithm kAlgorithms[];
extern const std::size_t kAlgorithmCount;
