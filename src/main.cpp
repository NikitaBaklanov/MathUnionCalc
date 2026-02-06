#include "Menu.h"
#include <iostream>
#include <locale>

int main()
{
    setlocale(LC_ALL, "Russian");

    Menu menu;
    menu.run();
    std::cin.get();
    system("pause");
    return 0;
}