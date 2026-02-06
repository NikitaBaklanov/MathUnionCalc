#include "Menu.h"
#include <iostream>
#include <cstdlib>

Menu::Menu() : currentUniversum(nullptr) {}

Menu::~Menu() {
    delete currentUniversum;
    for (auto set : sets) {
        delete set;
    }
    for (auto set : resultSets) {
        delete set;
    }
    sets.clear();
    resultSets.clear();
}

void Menu::clearScreen() {
    system("cls");
}

void Menu::run() {
    int choice;

    do {
        clearScreen();
        displayMainMenu();
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        clearScreen();

        switch (choice) {
        case 1:
            createUniversum();
            break;
        case 2:
            createSet();
            break;
        case 3:
            deleteUniversum();
            break;
        case 4:
            deleteSet();
            break;
        case 5:
            performOperation();
            break;
        case 6:
            checkElementMembership();
            break;
        case 7:
            checkSubset();
            break;
        case 8:
            displayAllSets();
            break;
        case 0:
            std::cout << "Выход из программы..." << std::endl;
            break;
        default:
            std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
        }

        if (choice != 0) {
            std::cout << "\nНажмите Enter для продолжения...";
            std::cin.get();
        }
    } while (choice != 0);
}

void Menu::displayMainMenu() {
    std::cout << "=== КАЛЬКУЛЯТОР МНОЖЕСТВ ===" << std::endl;
    if (currentUniversum) {
        std::cout << "Текущий универсум: '" << currentUniversum->getAllElements().size() << " элементов'" << std::endl;
    }
    else {
        std::cout << "Универсум не создан" << std::endl;
    }
    std::cout << "Основных множеств: " << sets.size() << std::endl;
    std::cout << "Результирующих множеств: " << resultSets.size() << std::endl;
    std::cout << "=============================" << std::endl;
    std::cout << "1) Создать и заполнить универсум" << std::endl;
    std::cout << "2) Создать множество" << std::endl;
    std::cout << "=============================" << std::endl;
    std::cout << "3) Удалить универсум" << std::endl;
    std::cout << "4) Удалить множество" << std::endl;
    std::cout << "=============================" << std::endl;
    std::cout << "5) Выполнить операцию над множествами" << std::endl;
    std::cout << "6) Проверить принадлежность ЭЛЕМЕНТА МНОЖЕСТВУ" << std::endl;
    std::cout << "7) Проверить включение ПОДМНОЖЕСТВА в МНОЖЕСТВО" << std::endl;
    std::cout << "=============================" << std::endl;
    std::cout << "8) Вывести все множества и универсум" << std::endl;
    std::cout << "0) Выход" << std::endl;
    std::cout << "Выберите действие: ";
}

void Menu::createUniversum() {
    if (currentUniversum) {
        std::cout << "Универсум уже создан! Сначала удалите текущий." << std::endl;
        return;
    }

    std::string name;
    std::cout << "Введите название универсума: ";
    std::getline(std::cin, name);

    currentUniversum = new Universum(name);
    currentUniversum->fillUniversum();
    std::cout << "Универсум '" << name << "' успешно создан и заполнен!" << std::endl;
}

void Menu::createSet() {
    if (!currentUniversum) {
        std::cout << "Сначала создайте универсум!" << std::endl;
        return;
    }

    if (currentUniversum->getUniversumSize() == 0) {
        std::cout << "Универсум пуст! Сначала заполните универсум элементами." << std::endl;
        return;
    }

    char name = inputSetName();
    if (findSetByName(name)) {
        std::cout << "Множество с именем '" << name << "' уже существует!" << std::endl;
        return;
    }

    MathUnion* newSet = new MathUnion(name);

    if (newSet->getSize() == 0) {
        std::cout << "Ошибка при создании множества! Множество не было создано." << std::endl;
        cleanupFailedSet(newSet);
        return;
    }

    currentUniversum->addUnion(newSet);
    sets.push_back(newSet);
    std::cout << "Множество " << name << " успешно создано!" << std::endl;
}

void Menu::cleanupFailedSet(MathUnion* set) {
    if (set) {
        delete set;
    }
}

void Menu::deleteSet() {
    if (!currentUniversum) {
        std::cout << "Сначала создайте универсум!" << std::endl;
        return;
    }

    if (sets.empty() && resultSets.empty()) {
        std::cout << "Нет множеств для удаления!" << std::endl;
        return;
    }

    std::cout << "=== УДАЛЕНИЕ МНОЖЕСТВА ===" << std::endl;
    displayAllSetsIncludingResults();

    MathUnion* setToDelete = selectSet("Выберите множество для удаления: ");
    if (!setToDelete) {
        std::cout << "Множество не найдено!" << std::endl;
        return;
    }

    char setName = setToDelete->getName();

    for (auto it = sets.begin(); it != sets.end(); ) {
        if (*it == setToDelete) {
            it = sets.erase(it);
            break;
        }
        else {
            ++it;
        }
    }
    for (auto it = resultSets.begin(); it != resultSets.end(); ) {
        if (*it == setToDelete) {
            it = resultSets.erase(it);
            break;
        }
        else {
            ++it;
        }
    }

    // Удаляем из универсума
    currentUniversum->removeUnion(setToDelete);

    // Освобождаем память
    delete setToDelete;

    std::cout << "Множество " << setName << " успешно удалено!" << std::endl;
}
void Menu::performOperation() {
    if (!currentUniversum || sets.empty() || sets.size() < 2) {
        std::cout << "Недостаточно множеств для операций!" << std::endl;
        return;
    }

    int choice;
    std::cout << "=== ОПЕРАЦИИ НАД МНОЖЕСТВАМИ ===" << std::endl;
    std::cout << "1. Пересечение (*)" << std::endl;
    std::cout << "2. Объединение (+)" << std::endl;
    std::cout << "3. Разность (\\)" << std::endl;
    std::cout << "4. Симметрическая разность (%)" << std::endl;
    std::cout << "5. Дополнение (!)" << std::endl;
    std::cout << "0. Назад" << std::endl;
    std::cout << "Выберите операцию: ";

    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    clearScreen();

    switch (choice) {
    case 1:
        intersectionOperation();
        break;
    case 2:
        unionOperation();
        break;
    case 3:
        differenceOperation();
        break;
    case 4:
        symmetricDifferenceOperation();
        break;
    case 5:
        complementOperation();
        break;
    case 0:
        return;
    default:
        std::cout << "Неверный выбор!" << std::endl;
    }
}

// Реализация операций над множествами
void Menu::intersectionOperation() {
    std::cout << "=== ПЕРЕСЕЧЕНИЕ МНОЖЕСТВ ===" << std::endl;
    displayAllSetsIncludingResults();

    MathUnion* set1 = selectSet("Выберите первое множество: ");
    if (!set1) return;

    MathUnion* set2 = selectSet("Выберите второе множество: ");
    if (!set2) return;

    MathUnion result = (*set1) * (*set2);
    result.setName('I');
    MathUnion* resultPtr = new MathUnion(result);
    addResultSet(resultPtr, "пересечения");

    std::cout << "Результат пересечения: " << result << std::endl;
}

void Menu::unionOperation() {
    std::cout << "=== ОБЪЕДИНЕНИЕ МНОЖЕСТВ ===" << std::endl;
    displayAllSetsIncludingResults();

    MathUnion* set1 = selectSet("Выберите первое множество: ");
    if (!set1) return;

    MathUnion* set2 = selectSet("Выберите второе множество: ");
    if (!set2) return;

    MathUnion result = (*set1) + (*set2);
    result.setName('U');
    MathUnion* resultPtr = new MathUnion(result);
    addResultSet(resultPtr, "объединения");

    std::cout << "Результат объединения: " << result << std::endl;
}

void Menu::differenceOperation() {
    std::cout << "=== РАЗНОСТЬ МНОЖЕСТВ ===" << std::endl;
    displayAllSetsIncludingResults();

    MathUnion* set1 = selectSet("Выберите множество, из которого вычитаем: ");
    if (!set1) return;

    MathUnion* set2 = selectSet("Выберите множество, которое вычитаем: ");
    if (!set2) return;

    MathUnion result = (*set1) / (*set2);
    result.setName('D');
    MathUnion* resultPtr = new MathUnion(result);
    addResultSet(resultPtr, "разности");

    std::cout << "Результат разности: " << result << std::endl;
}

void Menu::symmetricDifferenceOperation() {
    std::cout << "=== СИММЕТРИЧЕСКАЯ РАЗНОСТЬ МНОЖЕСТВ ===" << std::endl;
    displayAllSetsIncludingResults();

    MathUnion* set1 = selectSet("Выберите первое множество: ");
    if (!set1) return;

    MathUnion* set2 = selectSet("Выберите второе множество: ");
    if (!set2) return;

    MathUnion result = (*set1) % (*set2);
    result.setName('S');
    MathUnion* resultPtr = new MathUnion(result);
    addResultSet(resultPtr, "симметрической разности");

    std::cout << "Результат симметрической разности: " << result << std::endl;
}

void Menu::complementOperation() {
    std::cout << "=== ДОПОЛНЕНИЕ МНОЖЕСТВА ===" << std::endl;
    displayAllSetsIncludingResults();

    MathUnion* set = selectSet("Выберите множество для дополнения: ");
    if (!set) return;

    MathUnion result = !(*set);
    result.setName('C');
    MathUnion* resultPtr = new MathUnion(result);
    addResultSet(resultPtr, "дополнения");

    std::cout << "Результат дополнения: " << result << std::endl;
}

void Menu::checkElementMembership() {
    if (!currentUniversum || sets.empty()) {
        std::cout << "Нет множеств для проверки!" << std::endl;
        return;
    }

    std::cout << "=== ПРОВЕРКА ПРИНАДЛЕЖНОСТИ ЭЛЕМЕНТА ===" << std::endl;
    displayAllSetsIncludingResults();

    MathUnion* set = selectSet("Выберите множество для проверки: ");
    if (!set) return;

    int element;
    std::cout << "Введите элемент для проверки: ";
    std::cin >> element;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::vector<int> setElements = set->getArray();
    bool isMember = CheckingNumberInArray(setElements, element);

    std::cout << "Элемент " << element << (isMember ? " ПРИНАДЛЕЖИТ" : " НЕ ПРИНАДЛЕЖИТ")
        << " множеству " << set->getName() << std::endl;
}

void Menu::checkSubset() {
    if (!currentUniversum || sets.size() < 2) {
        std::cout << "Недостаточно множеств для проверки!" << std::endl;
        return;
    }

    std::cout << "=== ПРОВЕРКА ВКЛЮЧЕНИЯ ПОДМНОЖЕСТВА ===" << std::endl;
    displayAllSetsIncludingResults();

    MathUnion* mainSet = selectSet("Выберите главное множество: ");
    if (!mainSet) return;

    MathUnion* subset = selectSet("Выберите подмножество для проверки: ");
    if (!subset) return;

    // Проверка подмножества: все элементы subset должны быть в mainSet
    std::vector<int> mainElements = mainSet->getArray();
    std::vector<int> subElements = subset->getArray();

    bool isSubset = true;
    for (int elem : subElements) {
        if (!CheckingNumberInArray(mainElements, elem)) {
            isSubset = false;
            break;
        }
    }

    std::cout << "Множество " << subset->getName()
        << (isSubset ? " ЯВЛЯЕТСЯ" : " НЕ ЯВЛЯЕТСЯ")
        << " подмножеством множества " << mainSet->getName() << std::endl;
}

void Menu::deleteUniversum() {
    if (!currentUniversum) {
        std::cout << "Универсум не создан!" << std::endl;
        return;
    }

    delete currentUniversum;
    currentUniversum = nullptr;

    for (auto set : sets) {
        delete set;
    }
    for (auto set : resultSets) {
        delete set;
    }
    sets.clear();
    resultSets.clear();

    std::cout << "Универсум и все множества удалены!" << std::endl;
}

void Menu::displaySetsList() {
    std::cout << "Доступные множества:" << std::endl;
    for (size_t i = 0; i < sets.size(); ++i) {
        std::cout << i + 1 << ". Множество " << sets[i]->getName() << " (размер: " << sets[i]->getSize() << ")" << std::endl;
    }
    for (size_t i = 0; i < resultSets.size(); ++i) {
        std::cout << "R" << i + 1 << ". Результат " << resultSets[i]->getName() << " (размер: " << resultSets[i]->getSize() << ")" << std::endl;
    }
}

void Menu::displayAllSetsIncludingResults() {
    if (sets.empty() && resultSets.empty()) {
        std::cout << "Нет множеств для отображения!" << std::endl;
        return;
    }

    if (!sets.empty()) {
        std::cout << "=== ОСНОВНЫЕ МНОЖЕСТВА ===" << std::endl;
        for (const auto& set : sets) {
            std::cout << *set;
        }
    }

    if (!resultSets.empty()) {
        std::cout << "=== РЕЗУЛЬТИРУЮЩИЕ МНОЖЕСТВА ===" << std::endl;
        for (const auto& set : resultSets) {
            std::cout << *set;
        }
    }
}

void Menu::displayAllSets() {
    if (!currentUniversum) {
        std::cout << "Универсум не создан!" << std::endl;
        return;
    }

    std::cout << "=== УНИВЕРСУМ ===" << std::endl;
    std::cout << "Универсум '" << currentUniversum->getNameUniversum() << "' содержит "
        << currentUniversum->getUniversumSize() << " уникальных элементов:" << std::endl;

    std::vector<int> universumElements = currentUniversum->getAllElements();
    std::cout << "Все элементы универсума: ";
    for (int elem : universumElements) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;

    // Получаем все множества из универсума
    std::vector<MathUnion*> universumSets = currentUniversum->getSetsUniversum();
    if (universumSets.empty()) {
        std::cout << "В универсуме нет множеств." << std::endl;
    }
    else {
        std::cout << "И следующие множества:" << std::endl;
        for (MathUnion* set : universumSets) {
            std::cout << "Множество " << set->getName() << " (размер: " << set->getSize() << ")" << std::endl;
        }
    }
    std::cout << std::endl;

    // Основные множества
    if (!sets.empty()) {
        std::cout << "=== ОСНОВНЫЕ МНОЖЕСТВА ===" << std::endl;
        for (const auto& set : sets) {
            std::cout << *set;
        }
    }

    // Результирующие множества
    if (!resultSets.empty()) {
        std::cout << "=== РЕЗУЛЬТИРУЮЩИЕ МНОЖЕСТВА ===" << std::endl;
        for (const auto& set : resultSets) {
            std::cout << *set;
        }
    }
}

MathUnion* Menu::selectSet(const std::string& prompt) {
    if (sets.empty() && resultSets.empty()) {
        std::cout << "Нет доступных множеств!" << std::endl;
        return nullptr;
    }

    displaySetsList();
    std::cout << prompt;

    std::string input;
    std::getline(std::cin, input);

    // Обработка ввода для основных множеств (числа)
    if (isdigit(input[0])) {
        int index = std::stoi(input) - 1;
        if (index >= 0 && index < static_cast<int>(sets.size())) {
            return sets[index];
        }
    }
    // Обработка ввода для результирующих множеств (R1, R2, etc.)
    else if (input.length() > 1 && (input[0] == 'R' || input[0] == 'r') && isdigit(input[1])) {
        int index = std::stoi(input.substr(1)) - 1;
        if (index >= 0 && index < static_cast<int>(resultSets.size())) {
            return resultSets[index];
        }
    }

    std::cout << "Неверный выбор множества!" << std::endl;
    return nullptr;
}

MathUnion* Menu::findSetByName(char name) {
    for (auto set : sets) {
        if (set->getName() == name) {
            return set;
        }
    }
    for (auto set : resultSets) {
        if (set->getName() == name) {
            return set;
        }
    }
    return nullptr;
}

char Menu::inputSetName() {
    char name;
    std::cout << "Введите название множества (один символ): ";
    std::cin >> name;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return name;
}

void Menu::addResultSet(MathUnion* result, const std::string& operationName) {
    resultSets.push_back(result);
    std::cout << "Результат " << operationName << " сохранен как множество " << result->getName() << std::endl;
}