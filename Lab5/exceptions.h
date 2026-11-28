// Лабораторна робота №5 (Testing of code). Варіант 6
// Ієрархія власних класів виключень програми
#pragma once
#include <stdexcept>
#include <string>

// Базовий клас для всіх помилок програми
class CalcException : public std::runtime_error
{
public:
    explicit CalcException(const std::string& msg) : std::runtime_error(msg) {}
};

// Некоректні параметри задачі (n < 1, a >= b, h <= 0)
class InvalidParamException : public CalcException
{
public:
    explicit InvalidParamException(const std::string& msg) : CalcException(msg) {}
};

// Некоректне введення (не число, не ціле число, порожній рядок)
class InvalidInputException : public CalcException
{
public:
    explicit InvalidInputException(const std::string& msg) : CalcException(msg) {}
};

// Переповнення: результат не вміщується у double
class CalcOverflowException : public CalcException
{
public:
    explicit CalcOverflowException(const std::string& msg) : CalcException(msg) {}
};

// Помилки роботи з файлами
class FileException : public CalcException
{
public:
    explicit FileException(const std::string& msg) : CalcException(msg) {}
};
