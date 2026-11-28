// Лабораторна робота №5. Testing of code
// Варіант 6. Оголошення функцій програми
#pragma once
#include "exceptions.h"
#include <string>
#include <vector>
#include <utility>

// Перевірка параметра n (n >= 1). Генерує InvalidParamException
void checkValidParams(int n);

// Перевірка інтервалу [a, b] і кроку h (a < b, h > 0).
// Генерує InvalidParamException
void checkValidInterval(double a, double b, double h);

// Перетворення рядка на ціле число з перевіркою коректності.
// "abc", "2.5", "" -> InvalidInputException
int checkValidInputInt(const std::string& s);

// Перетворення рядка на дійсне число з перевіркою коректності.
// "abc", "1,5", "" -> InvalidInputException
double checkValidInputDouble(const std::string& s);

// Обчислення y(x, n) за формулою варіанта 6.
// Генерує InvalidParamException (n < 1) або CalcOverflowException
double calculate(double x, int n);

// Обчислення значень y на інтервалі [a, b] з кроком h
std::vector<std::pair<double, double>> calculateRange(double a, double b, double h, int n);

// ---------- Функції роботи з результатами і файлами ----------

// Набір вхідних параметрів розрахунку
struct Params
{
    int n;
    double a, b, h;
};

// Статистика за отриманими значеннями y
struct Statistics
{
    double minY, maxY, avgY;
    int count;
};

// Запис одного результату у рядок, напр. "x = -1.000; y = 14.0000"
std::string formatResultLine(double x, double y);

// Перетворення таблиці результатів у набір рядків
std::vector<std::string> buildResultLines(const std::vector<std::pair<double, double>>& table);

// Обчислення мінімального, максимального і середнього значень y
Statistics calculateStatistics(const std::vector<std::pair<double, double>>& table);

// Запис рядків у текстовий файл. Генерує FileException
void saveLinesToFile(const std::string& fileName, const std::vector<std::string>& lines);

// Зчитування параметрів "n a b h" з текстового файлу.
// Генерує FileException, InvalidInputException або InvalidParamException
Params readParamsFromFile(const std::string& fileName);
