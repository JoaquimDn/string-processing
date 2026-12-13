#pragma once

#include "chars.h"

// Каждая строка таблицы — список ячеек; первая строка — заголовок.
std::vector<Words> run_benchmark();
Words format_table(const std::vector<Words>& rows);
