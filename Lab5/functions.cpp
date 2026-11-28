// Лабораторна робота №5. Testing of code
// Варіант 6. Реалізація функцій програми
#include "functions.h"
#include <stdexcept>
#include <cmath>
#include <fstream>   // робота з файлами
#include <sstream>   // запис результатів у рядки
#include <iomanip>
#include <algorithm>

using namespace std;

void checkValidParams(int n)
{
    if (n < 1)
        throw InvalidParamException("Параметр n має бути цілим числом >= 1");
}

void checkValidInterval(double a, double b, double h)
{
    if (a >= b)
        throw InvalidParamException("Початок інтервалу a має бути менше кінця b");
    if (h <= 0)
        throw InvalidParamException("Крок h має бути додатним");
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
    catch (const std::logic_error&)   // stoi/stod: invalid_argument, out_of_range
    {
        throw InvalidInputException("Введено не ціле число: \"" + s + "\"");
    }
    if (pos != t.size())   // залишились символи, наприклад "2.5" або "7abc"
        throw InvalidInputException("Введено не ціле число: \"" + s + "\"");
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
    catch (const std::logic_error&)   // stoi/stod: invalid_argument, out_of_range
    {
        throw InvalidInputException("Введено не число: \"" + s + "\"");
    }
    if (pos != t.size() || !isfinite(value))
        throw InvalidInputException("Введено не число: \"" + s + "\"");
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
        throw CalcOverflowException("Результат виходить за межі типу double");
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

// ---------- Функції роботи з результатами і файлами ----------

string formatResultLine(double x, double y)
{
    ostringstream out;                 // запис результату в рядок
    out << fixed << "x = " << setprecision(3) << x
        << "; y = " << setprecision(4) << y;
    return out.str();
}

vector<string> buildResultLines(const vector<pair<double, double>>& table)
{
    vector<string> lines;
    for (const auto& p : table)
        lines.push_back(formatResultLine(p.first, p.second));
    return lines;
}

Statistics calculateStatistics(const vector<pair<double, double>>& table)
{
    if (table.empty())
        throw InvalidParamException("Немає результатів для обчислення статистики");
    Statistics st;
    st.minY = st.maxY = table[0].second;
    double sum = 0;
    for (const auto& p : table)
    {
        st.minY = min(st.minY, p.second);
        st.maxY = max(st.maxY, p.second);
        sum += p.second;
    }
    st.count = (int)table.size();
    st.avgY = sum / st.count;
    return st;
}

void saveLinesToFile(const string& fileName, const vector<string>& lines)
{
    ofstream fout(fileName);
    if (!fout.is_open())
        throw FileException("Не вдалося відкрити файл для запису: " + fileName);
    for (const auto& line : lines)
        fout << line << endl;
}

Params readParamsFromFile(const string& fileName)
{
    ifstream fin(fileName);
    if (!fin.is_open())
        throw FileException("Не вдалося відкрити файл: " + fileName);
    string sn, sa, sb, sh;
    if (!(fin >> sn >> sa >> sb >> sh))
        throw InvalidInputException("Файл повинен містити 4 значення: n a b h");
    Params p;
    p.n = checkValidInputInt(sn);        // повторно використовуємо функції перевірки
    p.a = checkValidInputDouble(sa);
    p.b = checkValidInputDouble(sb);
    p.h = checkValidInputDouble(sh);
    checkValidParams(p.n);
    checkValidInterval(p.a, p.b, p.h);
    return p;
}
