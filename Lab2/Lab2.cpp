// Лабораторна робота №2
// Тема: Розробка програмного забезпечення для вирішення задачі
//       з розрахунку значень заданого виразу
// Виконав: Войтенко М. О., група КН-Д226. Варіант 6
//
//        | sum_{i=0}^{n} (x - i)^2,                    x <= 0
//   y =  |
//        | prod_{i=1}^{n} prod_{j=0}^{n-1} (x - i - j), x > 0
//
// Обмеження: n - ціле число, n >= 1.

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <string>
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

// Обчислення значення y для заданих x та n
double calculateY(double x, int n)
{
    double y;
    if (x <= 0)
    {
        y = 0;                                  // сума
        for (int i = 0; i <= n; i++)
            y += (x - i) * (x - i);
    }
    else
    {
        y = 1;                                  // добуток
        for (int i = 1; i <= n; i++)
            for (int j = 0; j <= n - 1; j++)
                y *= (x - i - j);
    }
    if (y == 0) y = 0;                          // прибираємо "-0"
    return y;
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    if (inputRedirected()) atexit(waitKey);
    int n;
    double a, b, h;

    cout << "Лабораторна робота №2. Варіант 6" << endl;
    cout << "y = sum_{i=0}^{n} (x-i)^2,                   x <= 0" << endl;
    cout << "y = prod_{i=1}^{n} prod_{j=0}^{n-1} (x-i-j), x > 0" << endl << endl;

    // Введення n з перевіркою обмеження n >= 1
    cout << "Введіть n (ціле, n >= 1): ";
    cin >> n;
    if (inputRedirected()) cout << n << endl;
    while (n < 1)
    {
        cout << "Помилка: n має бути >= 1. Введіть n ще раз: ";
        cin >> n;
        if (inputRedirected()) cout << n << endl;
    }

    // Введення інтервалу [a, b] та кроку h
    cout << "Введіть початок інтервалу a: ";
    cin >> a;
    if (inputRedirected()) cout << a << endl;
    cout << "Введіть кінець інтервалу b (b > a): ";
    cin >> b;
    if (inputRedirected()) cout << b << endl;
    while (b <= a)
    {
        cout << "Помилка: b має бути більше a. Введіть b ще раз: ";
        cin >> b;
        if (inputRedirected()) cout << b << endl;
    }
    cout << "Введіть крок h (h > 0): ";
    cin >> h;
    if (inputRedirected()) cout << h << endl;
    while (h <= 0)
    {
        cout << "Помилка: крок має бути додатним. Введіть h ще раз: ";
        cin >> h;
        if (inputRedirected()) cout << h << endl;
    }

    cout << endl << "Вхідні дані: n = " << n << ", a = " << a
         << ", b = " << b << ", h = " << h << endl << endl;

    // Кількість кроків (рахуємо через ціле число, щоб уникнути
    // накопичення похибки при додаванні дробового кроку)
    int steps = (int)floor((b - a) / h + 1e-9);

    cout << setw(5) << "№" << setw(12) << "x" << setw(20) << "y" << endl;
    cout << string(37, '-') << endl;
    cout << fixed;
    for (int k = 0; k <= steps; k++)
    {
        double x = a + k * h;
        cout << setw(4) << k + 1 << setw(12) << setprecision(3) << x
             << setw(20) << setprecision(4) << calculateY(x, n) << endl;
    }

    // Запис результатів у файл за вибором користувача
    char answer;
    cout << endl << "Записати результати у файл results.txt? (y/n): ";
    cin >> answer;
    if (inputRedirected()) cout << answer << endl;
    if (answer == 'y' || answer == 'Y')
    {
        ofstream fout("results.txt");
        fout << "Варіант 6. n = " << n << ", a = " << a << ", b = " << b
             << ", h = " << h << endl;
        fout << fixed;
        for (int k = 0; k <= steps; k++)
        {
            double x = a + k * h;
            fout << "x = " << setprecision(3) << x << "\t y = "
                 << setprecision(4) << calculateY(x, n) << endl;
        }
        fout.close();
        cout << "Результати записано у файл results.txt" << endl;
    }
    else
    {
        cout << "Результати у файл не записувались." << endl;
    }
    return 0;
}
