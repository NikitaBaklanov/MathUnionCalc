// tests/test.cpp
#include "pch.h"
#include "common_test_helpers.h"
#include "../src/Universum.h"
#include "../src/MathUnion.h"
#include "../src/Menu.h"
#include <sstream>

// Тесты для проверки принадлежности элемента
TEST(ElementMembershipTest, InArray) {
    std::vector<int> arr = { 1, 2, 3, 4, 5 };
    EXPECT_TRUE(CheckingNumberInArray(arr, 3));
    EXPECT_FALSE(CheckingNumberInArray(arr, 6));
}

// Тест для шаблонной функции CheckingValue
TEST(TemplateFunctionTest, CheckingValueInt) {
    std::string input = "42\n";
    SimulateCin sim(input);
    int value = 0;
    int result = CheckingValue(&value, "Введите число: ");
    EXPECT_EQ(result, 42);
    EXPECT_EQ(value, 42);
}

TEST(TemplateFunctionTest, CheckingValueDouble) {
    std::string input = "3.14\n";
    SimulateCin sim(input);
    double value = 0;
    double result = CheckingValue(&value, "Введите число: ");
    EXPECT_DOUBLE_EQ(result, 3.14);
    EXPECT_DOUBLE_EQ(value, 3.14);
}

// Тест на некорректный ввод для CheckingValue
TEST(InputValidationTest, InvalidInput) {
    std::string input = "abc\n123\n";
    SimulateCin sim(input);

    CaptureCout cap;
    int value = 0;
    int result = CheckingValue(&value, "Введите число: ");

    std::string output = cap.str();
    EXPECT_TRUE(output.find("Ошибка") != std::string::npos ||
        output.find("ошибка") != std::string::npos);
    EXPECT_EQ(result, 123);
    EXPECT_EQ(value, 123);
}

// Основная функция для запуска тестов
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}