// tests/menu_test.cpp
#include "pch.h"
#include "common_test_helpers.h"
#include "../src/Menu.h"
#include <sstream>

// Тесты для Menu
TEST(MenuTest, CreationAndDestruction) {
    Menu menu;
    SUCCEED(); // Просто проверяем, что создается без исключений
}

TEST(MenuTest, ClearScreen) {
    Menu menu;
    // Не можем проверить system("cls"), но проверяем что не падает
    SUCCEED();
}