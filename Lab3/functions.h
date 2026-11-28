// Лабораторна робота №3. Тестування програмного забезпечення
// Варіант 6. Оголошення функцій програми
#pragma once
#include <string>
#include <vector>
#include <utility>

// Перевірка параметра n (n >= 1). Генерує std::invalid_argument
void checkValidParams(int n);

// Перевірка інтервалу [a, b] і кроку h (a < b, h > 0).
// Генерує std::invalid_argument
void checkValidInterval(double a, double b, double h);

// Перетворення рядка на ціле число з перевіркою коректності.
// "abc", "2.5", "" -> std::invalid_argument
int checkValidInputInt(const std::string& s);

// Перетворення рядка на дійсне число з перевіркою коректності.
// "abc", "1,5", "" -> std::invalid_argument
double checkValidInputDouble(const std::string& s);

// Обчислення y(x, n) за формулою варіанта 6.
// Генерує std::invalid_argument (n < 1) або std::overflow_error
double calculate(double x, int n);

// Обчислення значень y на інтервалі [a, b] з кроком h
std::vector<std::pair<double, double>> calculateRange(double a, double b, double h, int n);
