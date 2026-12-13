#pragma once

#include <string>
#include <vector>

// Индивидуальное задание: расстояние Левенштейна (динамическое программирование).
using Matrix = std::vector<std::vector<std::size_t>>;

Matrix levenshtein_matrix(const std::string& a, const std::string& b);
std::size_t levenshtein(const std::string& a, const std::string& b);
