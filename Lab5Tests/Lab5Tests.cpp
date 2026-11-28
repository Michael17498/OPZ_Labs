// Лабораторна робота №5. Unit testing. Варіант 6
// Тести згруповані за функціями; імена: testedFunction_arguments_expectedResult
#include "CppUnitTest.h"
#include "../Lab5/functions.cpp"
#include <filesystem>
#include <fstream>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

// Тимчасовий файл для тестів роботи з файлами
static std::string tempFile(const std::string& name)
{
    return (std::filesystem::temp_directory_path() / name).string();
}

namespace Lab5Tests
{
    TEST_CLASS(CalculateTests)
    {
    public:
        TEST_METHOD(calculate_xMinus1_n2_returns14)
        {
            Assert::AreEqual(14.0, calculate(-1, 2), 1e-9);
        }
        TEST_METHOD(calculate_x0_n2_returns5)              // межа x = 0 -> сума
        {
            Assert::AreEqual(5.0, calculate(0, 2), 1e-9);
        }
        TEST_METHOD(calculate_xMinus2_5_n3_returns69)       // 6.25+12.25+20.25+30.25
        {
            Assert::AreEqual(69.0, calculate(-2.5, 3), 1e-9);
        }
        TEST_METHOD(calculate_x5_n2_returns72)
        {
            Assert::AreEqual(72.0, calculate(5, 2), 1e-9);
        }
        TEST_METHOD(calculate_x4_5_n3_returnsMinus9_228515625)
        {
            Assert::AreEqual(-9.228515625, calculate(4.5, 3), 1e-9);
        }
        TEST_METHOD(calculate_x3_n2_returns0)               // множник (3-1-2) = 0
        {
            Assert::AreEqual(0.0, calculate(3, 2), 1e-9);
        }
        TEST_METHOD(calculate_x1_n0_throwsInvalidParam)
        {
            Assert::ExpectException<InvalidParamException>([] { calculate(1, 0); });
        }
        TEST_METHOD(calculate_x1000_n20_throwsOverflow)
        {
            Assert::ExpectException<CalcOverflowException>([] { calculate(1000, 20); });
        }
        TEST_METHOD(calculate_overflow_isCalcException)    // перевірка ієрархії класів
        {
            bool caught = false;
            try { calculate(1000, 20); }
            catch (const CalcException&) { caught = true; }
            Assert::IsTrue(caught);
        }
    };

    TEST_CLASS(CheckValidParamsTests)
    {
    public:
        TEST_METHOD(checkValidParams_n1_noException)
        {
            checkValidParams(1);
            Assert::IsTrue(true);
        }
        TEST_METHOD(checkValidParams_n0_throwsInvalidParam)
        {
            Assert::ExpectException<InvalidParamException>([] { checkValidParams(0); });
        }
        TEST_METHOD(checkValidInterval_aEqualsB_throwsInvalidParam)
        {
            Assert::ExpectException<InvalidParamException>([] { checkValidInterval(1, 1, 0.5); });
        }
        TEST_METHOD(checkValidInterval_hMinus1_throwsInvalidParam)
        {
            Assert::ExpectException<InvalidParamException>([] { checkValidInterval(0, 1, -1); });
        }
    };

    TEST_CLASS(CheckValidInputTests)
    {
    public:
        TEST_METHOD(checkValidInputInt_spaces12spaces_returns12)
        {
            Assert::AreEqual(12, checkValidInputInt("  12 "));
        }
        TEST_METHOD(checkValidInputInt_7abc_throwsInvalidInput)
        {
            Assert::ExpectException<InvalidInputException>([] { checkValidInputInt("7abc"); });
        }
        TEST_METHOD(checkValidInputInt_hugeNumber_throwsInvalidInput)   // out_of_range
        {
            Assert::ExpectException<InvalidInputException>([] { checkValidInputInt("99999999999"); });
        }
        TEST_METHOD(checkValidInputDouble_0_25_returns0_25)
        {
            Assert::AreEqual(0.25, checkValidInputDouble("0.25"), 1e-12);
        }
        TEST_METHOD(checkValidInputDouble_empty_throwsInvalidInput)
        {
            Assert::ExpectException<InvalidInputException>([] { checkValidInputDouble(""); });
        }
    };

    TEST_CLASS(ResultsTests)
    {
    public:
        TEST_METHOD(calculateRange_a0_b1_h0_25_n1_returns5Points)
        {
            auto r = calculateRange(0, 1, 0.25, 1);
            Assert::AreEqual(5, (int)r.size());
            Assert::AreEqual(1.0, r.back().first, 1e-9);
        }
        TEST_METHOD(formatResultLine_xMinus1_y14_returnsString)
        {
            Assert::AreEqual(std::string("x = -1.000; y = 14.0000"), formatResultLine(-1, 14));
        }
        TEST_METHOD(buildResultLines_twoPoints_returns2Lines)
        {
            auto lines = buildResultLines({ {0, 5}, {1, 0} });
            Assert::AreEqual(2, (int)lines.size());
            Assert::AreEqual(std::string("x = 1.000; y = 0.0000"), lines[1]);
        }
        TEST_METHOD(calculateStatistics_threePoints_returnsMinMaxAvg)
        {
            Statistics st = calculateStatistics({ {0, 2}, {1, -4}, {2, 8} });
            Assert::AreEqual(-4.0, st.minY, 1e-9);
            Assert::AreEqual(8.0, st.maxY, 1e-9);
            Assert::AreEqual(2.0, st.avgY, 1e-9);
        }
        TEST_METHOD(calculateStatistics_empty_throwsInvalidParam)
        {
            Assert::ExpectException<InvalidParamException>([] { calculateStatistics({}); });
        }
    };

    TEST_CLASS(FileTests)
    {
    public:
        TEST_METHOD(saveLinesToFile_twoLines_fileContainsLines)
        {
            std::string name = tempFile("lab5_save_test.txt");
            saveLinesToFile(name, { "line1", "line2" });
            std::ifstream fin(name);
            std::string a, b;
            std::getline(fin, a);
            std::getline(fin, b);
            Assert::AreEqual(std::string("line1"), a);
            Assert::AreEqual(std::string("line2"), b);
        }
        TEST_METHOD(saveLinesToFile_badPath_throwsFileException)
        {
            Assert::ExpectException<FileException>([] { saveLinesToFile("Z:/no_such_dir/x/y.txt", { "a" }); });
        }
        TEST_METHOD(readParamsFromFile_validFile_returnsParams)
        {
            std::string name = tempFile("lab5_params_ok.txt");
            { std::ofstream f(name); f << "3 -2 2 0.5"; }
            Params p = readParamsFromFile(name);
            Assert::AreEqual(3, p.n);
            Assert::AreEqual(-2.0, p.a, 1e-9);
            Assert::AreEqual(2.0, p.b, 1e-9);
            Assert::AreEqual(0.5, p.h, 1e-9);
        }
        TEST_METHOD(readParamsFromFile_missingFile_throwsFileException)
        {
            Assert::ExpectException<FileException>([] { readParamsFromFile("no_such_file_123.txt"); });
        }
        TEST_METHOD(readParamsFromFile_nZero_throwsInvalidParam)
        {
            std::string name = tempFile("lab5_params_bad.txt");
            { std::ofstream f(name); f << "0 -2 2 0.5"; }
            Assert::ExpectException<InvalidParamException>([name] { readParamsFromFile(name); });
        }
        TEST_METHOD(readParamsFromFile_threeValues_throwsInvalidInput)
        {
            std::string name = tempFile("lab5_params_short.txt");
            { std::ofstream f(name); f << "2 -2 2"; }
            Assert::ExpectException<InvalidInputException>([name] { readParamsFromFile(name); });
        }
    };
}
