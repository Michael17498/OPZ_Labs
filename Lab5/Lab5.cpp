// Лабораторна робота №5. Testing of code
// Виконав: Войтенко М. О., група КН-Д226. Варіант 6
// Програма розбита на функції (functions.h/.cpp), помилки обробляються
// через ієрархію власних класів виключень (exceptions.h).
#include <iostream>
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

int readInt(const string& prompt)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!readLine(line)) throw runtime_error("Кінець вхідного потоку");
        try { return checkValidInputInt(line); }
        catch (const InvalidInputException& e) { cout << "  Помилка: " << e.what() << endl; }
    }
}

double readDouble(const string& prompt)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!readLine(line)) throw runtime_error("Кінець вхідного потоку");
        try { return checkValidInputDouble(line); }
        catch (const InvalidInputException& e) { cout << "  Помилка: " << e.what() << endl; }
    }
}

// Введення n з клавіатури з перевіркою обмеження
int readN()
{
    while (true)
    {
        int n = readInt("Введіть n (ціле, n >= 1): ");
        try { checkValidParams(n); return n; }
        catch (const InvalidParamException& e) { cout << "  Помилка: " << e.what() << endl; }
    }
}

// Введення всіх параметрів з клавіатури у структуру Params
Params readParamsFromKeyboard()
{
    Params p;
    p.n = readN();
    while (true)
    {
        p.a = readDouble("Введіть a: ");
        p.b = readDouble("Введіть b: ");
        p.h = readDouble("Введіть крок h: ");
        try { checkValidInterval(p.a, p.b, p.h); return p; }
        catch (const InvalidParamException& e) { cout << "  Помилка: " << e.what() << endl; }
    }
}

// Обчислення таблиці, виведення рядків і статистики
vector<string> processTable(const Params& p)
{
    auto table = calculateRange(p.a, p.b, p.h, p.n);
    vector<string> lines = buildResultLines(table);      // результати у рядках
    cout << endl << "Параметри: n = " << p.n << ", a = " << p.a
         << ", b = " << p.b << ", h = " << p.h << endl;
    for (size_t k = 0; k < lines.size(); k++)
        cout << setw(4) << k + 1 << ".  " << lines[k] << endl;
    Statistics st = calculateStatistics(table);
    cout << fixed << setprecision(4)
         << "Статистика: точок = " << st.count << ", min y = " << st.minY
         << ", max y = " << st.maxY << ", середнє y = " << st.avgY << endl;
    cout.unsetf(ios::fixed);
    cout << setprecision(6);
    return lines;
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    if (inputRedirected()) atexit(waitKey);
    cout << "Лабораторна робота №5. Testing of code. Варіант 6" << endl;
    cout << "y = sum_{i=0}^{n} (x-i)^2,                   x <= 0" << endl;
    cout << "y = prod_{i=1}^{n} prod_{j=0}^{n-1} (x-i-j), x > 0" << endl;

    vector<string> lastResults;          // останні результати в рядках
    try
    {
        while (true)                     // меню замість одноразового запуску
        {
            cout << endl << "========== МЕНЮ ==========" << endl
                 << "1 - Обчислити одне значення y(x)" << endl
                 << "2 - Обчислити таблицю (введення з клавіатури)" << endl
                 << "3 - Обчислити таблицю (параметри з файлу)" << endl
                 << "4 - Зберегти останні результати у файл" << endl
                 << "0 - Вихід" << endl;
            int choice = readInt("Ваш вибір: ");
            try
            {
                if (choice == 0)
                {
                    cout << "Роботу завершено." << endl;
                    break;
                }
                else if (choice == 1)    // простий режим
                {
                    int n = readN();
                    double x = readDouble("Введіть x: ");
                    double y = calculate(x, n);
                    lastResults = { formatResultLine(x, y) };
                    cout << "Результат: " << lastResults[0] << endl;
                }
                else if (choice == 2)
                {
                    lastResults = processTable(readParamsFromKeyboard());
                }
                else if (choice == 3)    // зчитування з файлу
                {
                    cout << "Введіть ім'я файлу з параметрами: ";
                    string name;
                    readLine(name);
                    Params p = readParamsFromFile(name);
                    lastResults = processTable(p);
                }
                else if (choice == 4)    // збереження у файл з вибраним ім'ям
                {
                    if (lastResults.empty())
                    {
                        cout << "Спочатку виконайте розрахунок." << endl;
                        continue;
                    }
                    cout << "Введіть ім'я файлу для збереження: ";
                    string name;
                    readLine(name);
                    saveLinesToFile(name, lastResults);
                    cout << "Збережено рядків: " << lastResults.size()
                         << " у файл " << name << endl;
                }
                else
                {
                    cout << "Невідомий пункт меню." << endl;
                }
            }
            // обробка власних виключень: помилка в пункті меню не зупиняє програму
            catch (const FileException& e)
            {
                cout << "  Помилка файлу: " << e.what() << endl;
            }
            catch (const CalcOverflowException& e)
            {
                cout << "  Переповнення: " << e.what() << endl;
            }
            catch (const CalcException& e)
            {
                cout << "  Помилка даних: " << e.what() << endl;
            }
        }
    }
    catch (const exception& e)
    {
        cout << "Помилка: " << e.what() << endl;
        return 1;
    }
    return 0;
}
