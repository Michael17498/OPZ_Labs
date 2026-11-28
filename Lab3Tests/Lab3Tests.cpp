// Лабораторна робота №3. Модульні (unit) тести, варіант 6
// Підключаємо вихідний файл програми (аналог "Copy Path" з методички)
#include "CppUnitTest.h"
#include "../Lab3/functions.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab3Tests
{
    // ---------- Тести функції calculate ----------
    TEST_CLASS(CalculateTests)
    {
    public:
        // x <= 0, гілка суми: (-1)^2 + (-2)^2 + (-3)^2 = 14
        TEST_METHOD(calculate_xMinus1_n2_returns14)
        {
            Assert::AreEqual(14.0, calculate(-1, 2), 1e-9);
        }
        // межа x = 0 належить гілці суми: 0^2 + (-1)^2 = 1
        TEST_METHOD(calculate_x0_n1_returns1)
        {
            Assert::AreEqual(1.0, calculate(0, 1), 1e-9);
        }
        // x > 0, n = 1: (5 - 1 - 0) = 4
        TEST_METHOD(calculate_x5_n1_returns4)
        {
            Assert::AreEqual(4.0, calculate(5, 1), 1e-9);
        }
        // x > 0, n = 2: (5-1)(5-2)(5-2)(5-3) = 72
        TEST_METHOD(calculate_x5_n2_returns72)
        {
            Assert::AreEqual(72.0, calculate(5, 2), 1e-9);
        }
        // добуток містить множник (2-1-1) = 0
        TEST_METHOD(calculate_x2_n2_returns0)
        {
            Assert::AreEqual(0.0, calculate(2, 2), 1e-9);
        }
        // дробове x > 0: (0.5 - 1) = -0.5
        TEST_METHOD(calculate_x0_5_n1_returnsMinus0_5)
        {
            Assert::AreEqual(-0.5, calculate(0.5, 1), 1e-9);
        }
        // некоректне n -> виключення
        TEST_METHOD(calculate_x1_n0_throwsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([] { calculate(1, 0); });
        }
        // дуже великий результат -> виключення переповнення
        TEST_METHOD(calculate_x1000_n20_throwsOverflow)
        {
            Assert::ExpectException<std::overflow_error>([] { calculate(1000, 20); });
        }
    };

    // ---------- Тести функції checkValidParams ----------
    TEST_CLASS(CheckValidParamsTests)
    {
    public:
        TEST_METHOD(checkValidParams_n1_noException)
        {
            checkValidParams(1);   // не повинно бути виключення
            Assert::IsTrue(true);
        }
        TEST_METHOD(checkValidParams_n0_throwsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([] { checkValidParams(0); });
        }
        TEST_METHOD(checkValidParams_nMinus5_throwsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([] { checkValidParams(-5); });
        }
    };

    // ---------- Тести функцій перевірки введення ----------
    TEST_CLASS(CheckValidInputTests)
    {
    public:
        TEST_METHOD(checkValidInputInt_7_returns7)
        {
            Assert::AreEqual(7, checkValidInputInt("7"));
        }
        TEST_METHOD(checkValidInputInt_abc_throwsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([] { checkValidInputInt("abc"); });
        }
        TEST_METHOD(checkValidInputInt_2_5_throwsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([] { checkValidInputInt("2.5"); });
        }
        TEST_METHOD(checkValidInputInt_empty_throwsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([] { checkValidInputInt(""); });
        }
        TEST_METHOD(checkValidInputDouble_minus1_5_returnsMinus1_5)
        {
            Assert::AreEqual(-1.5, checkValidInputDouble("-1.5"), 1e-9);
        }
        TEST_METHOD(checkValidInputDouble_x_throwsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([] { checkValidInputDouble("x"); });
        }
        TEST_METHOD(checkValidInputDouble_1comma5_throwsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([] { checkValidInputDouble("1,5"); });
        }
    };

    // ---------- Тести інтервалу і розрахунку на проміжку ----------
    TEST_CLASS(RangeTests)
    {
    public:
        TEST_METHOD(checkValidInterval_a5_b1_throwsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([] { checkValidInterval(5, 1, 0.5); });
        }
        TEST_METHOD(checkValidInterval_h0_throwsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([] { checkValidInterval(0, 1, 0); });
        }
        TEST_METHOD(calculateRange_aMinus1_b1_h0_5_n2_returns5Points)
        {
            auto r = calculateRange(-1, 1, 0.5, 2);
            Assert::AreEqual(5, (int)r.size());
            Assert::AreEqual(14.0, r[0].second, 1e-9);   // x = -1
            Assert::AreEqual(1.0, r[4].first, 1e-9);     // остання точка x = 1
        }
    };
}
