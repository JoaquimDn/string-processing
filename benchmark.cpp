#include "benchmark.h"

#include <chrono>
#include <cstdio>
#include <random>

#include "search.h"

namespace {

constexpr unsigned kSeed = 42;

struct Alphabet {
    const char* name;
    const char* symbols;
};

struct Case {
    std::size_t text_length;
    std::size_t pattern_length;
    int repeats;
};

const Alphabet kAlphabets[] = {
    {"ab", "ab"},
    {"a-z", "abcdefghijklmnopqrstuvwxyz"},
};

const Case kCases[] = {
    {1000, 5, 1000},
    {10000, 10, 200},
    {100000, 20, 30},
    {1000000, 50, 5},
};

std::string random_text(std::size_t length, const std::string& alphabet,
                        std::mt19937& rng) {
    std::uniform_int_distribution<std::size_t> pick(0, alphabet.size() - 1);
    std::string text;
    text.reserve(length);
    for (std::size_t i = 0; i < length; ++i) text += alphabet[pick(rng)];
    return text;
}

// Среднее время одного запуска, в миллисекундах.
double measure(SearchFunction run, const std::string& text,
               const std::string& pattern, int repeats, Positions& result) {
    auto start = std::chrono::steady_clock::now();
    for (int r = 0; r < repeats; ++r) result = run(text, pattern);
    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> elapsed = end - start;
    return elapsed.count() / repeats;
}

std::string format_ms(double ms) {
    char buffer[32];
    std::snprintf(buffer, sizeof(buffer), "%.4f", ms);
    return buffer;
}

}  // namespace

std::vector<Words> run_benchmark() {
    std::mt19937 rng(kSeed);
    std::vector<Words> rows;

    Words header = {"алфавит", "n", "m", "вхожд."};
    for (std::size_t a = 0; a < kAlgorithmCount; ++a) {
        header.push_back(std::string(kAlgorithms[a].name) + ", мс");
    }
    header.push_back("совпад.");
    rows.push_back(header);

    for (const Alphabet& alphabet : kAlphabets) {
        for (const Case& c : kCases) {
            std::string text = random_text(c.text_length, alphabet.symbols, rng);
            std::size_t start = c.text_length / 2;
            std::string pattern = substring(text, start, start + c.pattern_length);

            std::vector<Positions> results(kAlgorithmCount);
            Words times;
            for (std::size_t a = 0; a < kAlgorithmCount; ++a) {
                double ms = measure(kAlgorithms[a].run, text, pattern, c.repeats,
                                    results[a]);
                times.push_back(format_ms(ms));
            }

            bool same = true;
            for (std::size_t a = 1; a < kAlgorithmCount; ++a) {
                if (results[a] != results[0]) same = false;
            }

            Words row = {alphabet.name, std::to_string(c.text_length),
                         std::to_string(c.pattern_length),
                         std::to_string(results[0].size())};
            for (const std::string& t : times) row.push_back(t);
            row.push_back(same ? "да" : "НЕТ");
            rows.push_back(row);
        }
    }
    return rows;
}

Words format_table(const std::vector<Words>& rows) {
    std::vector<std::size_t> widths(rows[0].size(), 0);
    for (const Words& row : rows) {
        for (std::size_t k = 0; k < row.size(); ++k) {
            if (display_width(row[k]) > widths[k]) widths[k] = display_width(row[k]);
        }
    }
    Words lines;
    for (const Words& row : rows) {
        std::string line;
        for (std::size_t k = 0; k < row.size(); ++k) {
            line += pad_left(row[k], widths[k]) + "  ";
        }
        lines.push_back(line);
    }
    return lines;
}
