#include <chrono>
#include <cstdio>
#include <iostream>

#include "benchmark.h"
#include "editing.h"
#include "individual.h"
#include "search.h"
#include "selection.h"
#include "textio.h"
#include "tokenizer.h"
#include "transform.h"

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

const char* const kMenu =
    "\n"
    "1. Ввести последовательность (клавиатура или файл)\n"
    "2. Редактировать текст (пробелы, знаки, регистр)\n"
    "3. Выборка слов\n"
    "4. Преобразование слов\n"
    "5. Поиск подстроки\n"
    "6. Сравнение алгоритмов поиска\n"
    "7. Расстояние Левенштейна\n"
    "0. Выход\n";

void print_list(const std::string& title, const Words& items) {
    std::cout << title << ": ";
    if (items.empty()) {
        std::cout << "(нет)\n";
    } else {
        std::cout << join_words(items, " ") << '\n';
    }
}

void print_lines(const Words& lines) {
    for (const std::string& line : lines) std::cout << line << '\n';
}

std::string format_positions(const Positions& positions) {
    std::string result = "[";
    for (std::size_t i = 0; i < positions.size(); ++i) {
        if (i > 0) result += ", ";
        result += std::to_string(positions[i]);
    }
    return result + "]";
}

bool load_sequence(std::string& text) {
    std::string source = read_line("Источник: 1 — клавиатура, 2 — файл: ");
    std::string loaded;
    if (source == "2") {
        std::string path = read_line("Путь к файлу: ");
        if (!read_from_file(path, loaded)) {
            std::cout << "Не удалось открыть файл.\n";
            return false;
        }
    } else {
        loaded = read_line("Последовательность (в конце точка): ");
    }

    Words words = split_words(loaded);
    for (const std::string& problem : validate(loaded, words)) {
        std::cout << "Предупреждение: " << problem << '\n';
    }
    if (words.empty()) {
        std::cout << "Слов нет.\n";
        return false;
    }
    print_list("Слова", words);
    text = loaded;
    return true;
}

void show_editing(const std::string& text) {
    std::cout << "Исходный:      " << text << '\n';
    std::cout << "Отредактирован: " << edit_text(text) << '\n';
}

void show_selection(const Words& words) {
    print_list("Обратный порядок", reversed_words(words));
    print_list("По алфавиту", sort_words(words));
    print_list("Без цифр", words_without_digits(words));
    print_list("С повторяющимися буквами", words_with_repeated_letters(words));
    print_list("Первая буква встречается ещё раз", words_with_first_letter_repeated(words));
    WordGroups groups = group_by_content(words);
    print_list("Только буквы", groups.letters);
    print_list("Только цифры", groups.digits);
    print_list("Буквы и цифры", groups.mixed);
}

void show_transform(const Words& words) {
    print_list("Первая буква прописная", capitalize_first(words));

    std::vector<std::size_t> lengths = word_lengths(words);
    Words described;
    for (std::size_t i = 0; i < words.size(); ++i) {
        described.push_back(words[i] + "=" + std::to_string(lengths[i]));
    }
    print_list("Длины слов", described);

    std::string chars = read_line("Какие символы удалить: ");
    print_list("Без этих символов", remove_chars(words, chars));
    print_list("Цифры -> буквы", digits_to_letters(words));
    print_list("Цифры в конце", move_digits_to_end(words));

    std::cout << "Вертикально:\n";
    print_lines(vertical(words));
    std::cout << "В колонки:\n";
    print_lines(columns(words));
}

void show_search(const std::string& text) {
    std::string pattern = read_line("Подстрока: ");
    for (std::size_t a = 0; a < kAlgorithmCount; ++a) {
        auto start = std::chrono::steady_clock::now();
        Positions positions = kAlgorithms[a].run(text, pattern);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> ms = end - start;
        std::printf("%s %10.4f мс  позиции: %s\n",
                    pad_right(kAlgorithms[a].name, 10).c_str(), ms.count(),
                    format_positions(positions).c_str());
    }
}

void show_benchmark() {
    std::cout << "Идёт замер...\n";
    print_lines(format_table(run_benchmark()));
}

void show_levenshtein() {
    std::string a = read_line("Первое слово: ");
    std::string b = read_line("Второе слово: ");
    std::cout << "Расстояние: " << levenshtein(a, b) << '\n';
    if (read_line("Показать матрицу? (1 — да, 0 — нет): ") == "1") {
        for (const std::vector<std::size_t>& row : levenshtein_matrix(a, b)) {
            for (std::size_t value : row) std::printf("%3zu", value);
            std::cout << '\n';
        }
    }
}

}  // namespace

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::string text;
    bool loaded = false;

    while (std::cin) {
        std::cout << kMenu;
        std::string choice = read_line("> ");
        if (choice == "0" || !std::cin) break;

        if (choice == "1") {
            if (load_sequence(text)) loaded = true;
        } else if (choice == "6") {
            show_benchmark();
        } else if (choice == "7") {
            show_levenshtein();
        } else if (choice == "2" || choice == "3" || choice == "4" || choice == "5") {
            if (!loaded) {
                std::cout << "Сначала введите последовательность (пункт 1).\n";
                continue;
            }
            Words words = split_words(text);
            if (choice == "2") {
                show_editing(text);
            } else if (choice == "3") {
                show_selection(words);
            } else if (choice == "4") {
                show_transform(words);
            } else {
                show_search(edit_text(text));
            }
        } else {
            std::cout << "Неизвестный пункт меню.\n";
        }
    }
    return 0;
}
