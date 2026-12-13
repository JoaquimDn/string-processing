#include "individual.h"

namespace {

std::size_t min3(std::size_t a, std::size_t b, std::size_t c) {
    std::size_t m = a < b ? a : b;
    return m < c ? m : c;
}

}  // namespace

Matrix levenshtein_matrix(const std::string& a, const std::string& b) {
    const std::size_t rows = a.size() + 1;
    const std::size_t cols = b.size() + 1;
    Matrix d(rows, std::vector<std::size_t>(cols, 0));
    for (std::size_t i = 0; i < rows; ++i) d[i][0] = i;
    for (std::size_t j = 0; j < cols; ++j) d[0][j] = j;

    for (std::size_t i = 1; i < rows; ++i) {
        for (std::size_t j = 1; j < cols; ++j) {
            std::size_t cost = a[i - 1] == b[j - 1] ? 0 : 1;
            d[i][j] = min3(d[i - 1][j] + 1,          // удаление
                           d[i][j - 1] + 1,          // вставка
                           d[i - 1][j - 1] + cost);  // замена или совпадение
        }
    }
    return d;
}

std::size_t levenshtein(const std::string& a, const std::string& b) {
    return levenshtein_matrix(a, b)[a.size()][b.size()];
}
