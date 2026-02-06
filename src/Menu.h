#ifndef MENU_H
#define MENU_H

#include "Universum.h"
#include "MathUnion.h"
#include <vector>

class Menu
{
private:
    Universum* currentUniversum;
    std::vector<MathUnion*> sets;
    std::vector<MathUnion*> resultSets;

    void displayMainMenu();
    void createUniversum();
    void createSet();
    void performOperation();
    void checkElementMembership();
    void checkSubset();
    void displayAllSets();
    void deleteUniversum();
    void deleteSet();
    void clearScreen();

    // Методы для операций над множествами
    void intersectionOperation();
    void unionOperation();
    void differenceOperation();
    void symmetricDifferenceOperation();
    void complementOperation();

    // Вспомогательные методы
    void displaySetsList();
    void displayAllSetsIncludingResults();
    MathUnion* findSetByName(char name);
    MathUnion* selectSet(const std::string& prompt);
    char inputSetName();
    void addResultSet(MathUnion* result, const std::string& operationName);
    void cleanupFailedSet(MathUnion* set);

public:
    Menu();
    ~Menu();
    void run();
};

#endif // MENU_H