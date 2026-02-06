// tests/universum_test.cpp
#include "pch.h"
#include "common_test_helpers.h"
#include "../src/Universum.h"
#include <sstream>

// Тесты для Universum
TEST(UniversumTest, ConstructorAndGetters) {
    Universum univ("TestUniversum");
    EXPECT_EQ(univ.getNameUniversum(), "TestUniversum");
    EXPECT_EQ(univ.getUniversumSize(), 0);
}

TEST(UniversumTest, ContainsElement) {
    // Сначала заполним универсум
    std::string input = "1\n3\n10\n20\n30\n";
    SimulateCin sim(input);

    Universum univ("Test");
    univ.fillUniversum();

    // Тестируем containsElement
    EXPECT_TRUE(univ.containsElement(10));
    EXPECT_TRUE(univ.containsElement(20));
    EXPECT_TRUE(univ.containsElement(30));
    EXPECT_FALSE(univ.containsElement(40));
}

TEST(UniversumTest, EmptyUniversum) {
    Universum univ("Empty");
    EXPECT_EQ(univ.getUniversumSize(), 0);
    EXPECT_EQ(univ.getAllElements().size(), 0);
}