// Лабораторна робота №4. Наслідувані системи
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

// ======================================================================
// [ЗМІНА ЛР4] Нові функції наслідуваної системи
// ======================================================================

// [ЗМІНА ЛР4] Набір вхідних параметрів розрахунку
struct Params
{
    int n;
    double a, b, h;
};

// [ЗМІНА ЛР4] Статистика за отриманими значеннями y
struct Statistics
{
    double minY, maxY, avgY;
    int count;
};

// [ЗМІНА ЛР4] Запис одного результату у рядок, напр. "x = -1.000; y = 14.0000"
std::string formatResultLine(double x, double y);

// [ЗМІНА ЛР4] Перетворення таблиці результатів у набір рядків
std::vector<std::string> buildResultLines(const std::vector<std::pair<double, double>>& table);

// [ЗМІНА ЛР4] Обчислення мінімального, максимального і середнього значень y
Statistics calculateStatistics(const std::vector<std::pair<double, double>>& table);

// [ЗМІНА ЛР4] Запис рядків у текстовий файл. Генерує std::runtime_error
void saveLinesToFile(const std::string& fileName, const std::vector<std::string>& lines);

// [ЗМІНА ЛР4] Зчитування параметрів "n a b h" з текстового файлу.
// Генерує std::runtime_error (файл не відкрито) або std::invalid_argument
Params readParamsFromFile(const std::string& fileName);
