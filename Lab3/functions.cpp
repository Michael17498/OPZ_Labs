// Лабораторна робота №3. Тестування програмного забезпечення
// Варіант 6. Реалізація функцій програми
#include "functions.h"
#include <stdexcept>
#include <cmath>

using namespace std;

void checkValidParams(int n)
{
    if (n < 1)
        throw invalid_argument("Параметр n має бути цілим числом >= 1");
}

void checkValidInterval(double a, double b, double h)
{
    if (a >= b)
        throw invalid_argument("Початок інтервалу a має бути менше кінця b");
    if (h <= 0)
        throw invalid_argument("Крок h має бути додатним");
}

// Видалення пробілів на початку і в кінці рядка
static string trim(const string& s)
{
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

int checkValidInputInt(const string& s)
{
    string t = trim(s);
    size_t pos = 0;
    int value;
    try
    {
        value = stoi(t, &pos);
    }
    catch (const exception&)
    {
        throw invalid_argument("Введено не ціле число: \"" + s + "\"");
    }
    if (pos != t.size())   // залишились символи, наприклад "2.5" або "7abc"
        throw invalid_argument("Введено не ціле число: \"" + s + "\"");
    return value;
}

double checkValidInputDouble(const string& s)
{
    string t = trim(s);
    size_t pos = 0;
    double value;
    try
    {
        value = stod(t, &pos);
    }
    catch (const exception&)
    {
        throw invalid_argument("Введено не число: \"" + s + "\"");
    }
    if (pos != t.size() || !isfinite(value))
        throw invalid_argument("Введено не число: \"" + s + "\"");
    return value;
}

double calculate(double x, int n)
{
    checkValidParams(n);
    double y;
    if (x <= 0)
    {
        y = 0;
        for (int i = 0; i <= n; i++)
            y += (x - i) * (x - i);
    }
    else
    {
        y = 1;
        for (int i = 1; i <= n; i++)
            for (int j = 0; j <= n - 1; j++)
                y *= (x - i - j);
    }
    if (!isfinite(y))
        throw overflow_error("Результат виходить за межі типу double");
    if (y == 0) y = 0;   // прибираємо "-0"
    return y;
}

vector<pair<double, double>> calculateRange(double a, double b, double h, int n)
{
    checkValidParams(n);
    checkValidInterval(a, b, h);
    vector<pair<double, double>> result;
    int steps = (int)floor((b - a) / h + 1e-9);
    for (int k = 0; k <= steps; k++)
    {
        double x = a + k * h;
        result.push_back(make_pair(x, calculate(x, n)));
    }
    return result;
}
