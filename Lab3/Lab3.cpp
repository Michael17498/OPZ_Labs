// Лабораторна робота №3. Тестування програмного забезпечення
// Виконав: Войтенко М. О., група КН-Д226. Варіант 6
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <stdexcept>
#include "functions.h"
#ifdef _WIN32
#include <windows.h>
#endif

// Якщо вхідні дані подаються з файлу (перенаправлення "< input.txt"),
// введені значення дублюються на екран, щоб протокол роботи був повним
#ifdef _WIN32
#include <io.h>
#include <conio.h>
#include <cstdlib>
static bool inputRedirected() { return !_isatty(_fileno(stdin)); }
// пауза перед закриттям вікна консолі (чекає саме натискання клавіші)
static void waitKey() { std::cout << std::endl << "Натисніть будь-яку клавішу..." << std::flush; _getch(); }
#else
#include <unistd.h>
static bool inputRedirected() { return !isatty(fileno(stdin)); }
static void waitKey() {}
#endif

using namespace std;

// Зчитування рядка з клавіатури (з виведенням, якщо введення з файлу)
bool readLine(string& line)
{
    if (!getline(cin, line)) return false;
    if (inputRedirected()) cout << line << endl;
    return true;
}

// Зчитування цілого числа з повторним запитом при помилці
int readInt(const string& prompt)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!readLine(line)) throw runtime_error("Кінець вхідного потоку");
        try
        {
            return checkValidInputInt(line);
        }
        catch (const invalid_argument& e)
        {
            cout << "  Помилка: " << e.what() << endl;
        }
    }
}

// Зчитування дійсного числа з повторним запитом при помилці
double readDouble(const string& prompt)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!readLine(line)) throw runtime_error("Кінець вхідного потоку");
        try
        {
            return checkValidInputDouble(line);
        }
        catch (const invalid_argument& e)
        {
            cout << "  Помилка: " << e.what() << endl;
        }
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    if (inputRedirected()) atexit(waitKey);
    cout << "Лабораторна робота №3. Варіант 6" << endl;
    cout << "y = sum_{i=0}^{n} (x-i)^2,                   x <= 0" << endl;
    cout << "y = prod_{i=1}^{n} prod_{j=0}^{n-1} (x-i-j), x > 0" << endl << endl;
    try
    {
        int n;
        while (true)
        {
            n = readInt("Введіть n (ціле, n >= 1): ");
            try { checkValidParams(n); break; }
            catch (const invalid_argument& e) { cout << "  Помилка: " << e.what() << endl; }
        }
        double a, b, h;
        while (true)
        {
            a = readDouble("Введіть a: ");
            b = readDouble("Введіть b: ");
            h = readDouble("Введіть крок h: ");
            try { checkValidInterval(a, b, h); break; }
            catch (const invalid_argument& e) { cout << "  Помилка: " << e.what() << endl; }
        }

        cout << endl << setw(5) << "№" << setw(12) << "x" << setw(20) << "y" << endl;
        cout << string(37, '-') << endl << fixed;
        auto table = calculateRange(a, b, h, n);
        for (size_t k = 0; k < table.size(); k++)
            cout << setw(4) << k + 1 << setw(12) << setprecision(3) << table[k].first
                 << setw(20) << setprecision(4) << table[k].second << endl;

        string answer;
        cout << endl << "Записати результати у файл results.txt? (y/n): ";
        readLine(answer);
        if (answer == "y" || answer == "Y")
        {
            ofstream fout("results.txt");
            fout << fixed;
            for (auto& p : table)
                fout << "x = " << setprecision(3) << p.first << "\t y = "
                     << setprecision(4) << p.second << endl;
            cout << "Результати записано у файл results.txt" << endl;
        }
    }
    catch (const overflow_error& e)
    {
        cout << "Помилка обчислення: " << e.what() << endl;
        return 1;
    }
    catch (const exception& e)
    {
        cout << "Помилка: " << e.what() << endl;
        return 1;
    }
    return 0;
}
