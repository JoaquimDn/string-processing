#include <cassert>
#include <iostream>
#include <random>

#include "editing.h"
#include "individual.h"
#include "search.h"
#include "selection.h"
#include "tokenizer.h"
#include "transform.h"

namespace {

void test_split() {
    assert((split_words("  abc   d1  42 .") == Words{"abc", "d1", "42"}));
    assert((split_words("a,b;;c...") == Words{"a", "b", "c"}));
    assert(split_words("   ").empty());
}

void test_editing() {
    assert(normalize_spaces("  a   b  .") == "a b.");
    assert(squeeze_punctuation("a,, b!!! c...") == "a, b! c...");
    assert(squeeze_punctuation("konec....") == "konec.");
    assert(fix_word_case("pRiMEr") == "Primer");
    assert(fix_word_case("Abc") == "Abc");
    assert(edit_text("  pRiVet ,,  mir   .") == "Privet, Mir.");
}

void test_selection() {
    Words words = {"cab", "a1", "77", "anna", "bob"};
    assert((reversed_words(words) == Words{"bob", "anna", "77", "a1", "cab"}));
    assert((sort_words(words) == Words{"77", "a1", "anna", "bob", "cab"}));
    assert((words_without_digits(words) == Words{"cab", "anna", "bob"}));
    assert(has_repeated_letter("anna") && !has_repeated_letter("cab"));
    assert(first_letter_repeats("bob") && !first_letter_repeats("cab"));
    WordGroups g = group_by_content(words);
    assert((g.letters == Words{"cab", "anna", "bob"}));
    assert((g.digits == Words{"77"}));
    assert((g.mixed == Words{"a1"}));

    // Регистр латиницы не влияет на порядок, равные слова сохраняют порядок ввода.
    assert(compare_words("Apple", "apple") == 0);
    assert((sort_words({"Banana", "apple", "Apple"}) == Words{"apple", "Apple", "Banana"}));
}

void test_transform() {
    assert((capitalize_first({"abc", "1x"}) == Words{"Abc", "1x"}));
    assert((remove_chars({"abc12"}, "b2") == Words{"ac1"}));
    assert((digits_to_letters({"a19", "0"}) == Words{"aai", "0"}));
    assert((move_digits_to_end({"a1b2c"}) == Words{"abc12"}));
    assert((columns({"a", "bb", "ccc"}) == Words{"  a   bb", "ccc"}));
}

void test_chars() {
    assert(substring("abcdef", 2, 4) == "cd");
    assert(substring("abc", 1, 100) == "bc");
    assert(substring("abc", 5, 7).empty());
    assert(substring("abc", 2, 1).empty());
    assert(max_length({"ab", "мс"}) == 2);
    assert(display_width("мс") == 2);
}

void test_search_examples() {
    for (std::size_t a = 0; a < kAlgorithmCount; ++a) {
        SearchFunction f = kAlgorithms[a].run;
        assert((f("abababa", "aba") == Positions{0, 2, 4}));
        assert((f("aaaa", "aa") == Positions{0, 1, 2}));
        assert(f("abc", "d").empty());
        assert(f("ab", "abc").empty());
        assert(f("abc", "").empty());
    }
    assert((prefix_function("abab") == std::vector<std::size_t>{0, 0, 1, 2}));
    assert(prefix_function("").empty());
    assert((prefix_function("aabaaab") == std::vector<std::size_t>{0, 1, 0, 1, 2, 2, 3}));
}

std::string random_string(std::mt19937& rng, int min_len, int max_len) {
    std::uniform_int_distribution<int> length(min_len, max_len);
    std::uniform_int_distribution<int> letter(0, 2);
    std::string s;
    int n = length(rng);
    for (int i = 0; i < n; ++i) s += static_cast<char>('a' + letter(rng));
    return s;
}

// Контракт из search.h: на граничных случаях все три алгоритма совпадают.
void test_search_contract() {
    const std::string cases[][2] = {
        {"abc", ""}, {"", ""}, {"", "a"}, {"ab", "abc"},
        {"aaaaa", "aaa"}, {"abababab", "abab"}, {"abc", "abc"},
    };
    const Positions expected[] = {{}, {}, {}, {}, {0, 1, 2}, {0, 2, 4}, {0}};
    for (std::size_t k = 0; k < 7; ++k) {
        const std::string& text = cases[k][0];
        const std::string& pattern = cases[k][1];
        assert(naive_search(text, pattern) == expected[k]);
        assert(kmp_search(text, pattern) == expected[k]);
        assert(boyer_moore_search(text, pattern) == expected[k]);
    }
}

void test_search_random() {
    std::mt19937 rng(1);
    for (int t = 0; t < 5000; ++t) {
        std::string text = random_string(rng, 0, 60);
        std::string pattern = random_string(rng, 1, 8);
        Positions expected = naive_search(text, pattern);
        assert(kmp_search(text, pattern) == expected);
        assert(boyer_moore_search(text, pattern) == expected);
    }
}

void test_levenshtein() {
    assert(levenshtein("kitten", "sitting") == 3);
    assert(levenshtein("", "abc") == 3);
    assert(levenshtein("abc", "abc") == 0);
}

}  // namespace

int main() {
    test_chars();
    test_split();
    test_editing();
    test_selection();
    test_transform();
    test_search_examples();
    test_search_contract();
    test_search_random();
    test_levenshtein();
    std::cout << "Все тесты пройдены.\n";
    return 0;
}
