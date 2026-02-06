#include "Universum.h"
#include "MathUnion.h"
#include <cstdlib>
#include <sstream>
#include <string>
#include <ctime>

template <typename T>
T CheckingValue(T* value, std::string message) {
    std::string input;
    bool isValid = false;

    do {
        std::cout << message;
        std::getline(std::cin, input);

        std::istringstream iss(input);
        isValid = (iss >> *value) && (iss.eof());

        if (!isValid) {
            std::cout << "Ошибка: введите верное значение\n";
        }
    } while (!isValid);

    return *value;
}

int compare(const void* a, const void* b) {
    int arg1 = *static_cast<const int*>(a);
    int arg2 = *static_cast<const int*>(b);
    if (arg1 < arg2) return -1;
    if (arg1 > arg2) return 1;
    return 0;
}

bool CheckingNumberInArray(std::vector<int> array, int number) {
    for (int i = 0; i < array.size(); i++) {
        if (array[i] == number) {
            return true;
        }
    }
    return false;
}

Universum::Universum(std::string pNameUniversum) : nameUniversum(pNameUniversum) {
    size = 0;
    sets.clear();
    elements.clear();
    MathUnion::setUniversum(this);
}

void Universum::fillUniversum() {
    std::cout << "=== ЗАПОЛНЕНИЕ УНИВЕРСУМА ===" << std::endl;

    int choose = 0;
    std::cout << "Выберите способ заполнения универсума:\n1) Ручное заполнение\n2) С помощью ГСЧ\n";
    do {
        choose = CheckingValue(&choose, "");
    } while (!(choose >= 1 && choose <= 2));

    int number = 0;
    int max = 0, min = 0;
    int universumSize = 0;

    switch (choose) {
    case 1:
        universumSize = CheckingValue(&universumSize, "Введите размер универсума: ");
        std::cout << "Вводите элементы универсума:\n";
        for (int i = 0; i < universumSize; i++) {
            number = CheckingValue(&number, "");
            if (!CheckingNumberInArray(elements, number)) {
                elements.push_back(number);
                std::cout << "Элемент " << number << " добавлен в универсум\n";
            }
            else {
                std::cout << "Элемент " << number << " уже есть в универсуме. Введите другой элемент.\n";
                i--;
            }
        }
        qsort(elements.data(), elements.size(), sizeof(int), compare);
        break;
    case 2:
        universumSize = CheckingValue(&universumSize, "Введите размер универсума: ");
        srand(time(NULL));
        do {
            max = CheckingValue(&max, "Введите максимальный порог для генерации: ");
            min = CheckingValue(&min, "Введите минимальный порог для генерации: ");
            if (abs(max - min) + 1 < universumSize || max <= min) {
                std::cout << "Ошибка: значения введены не корректно\n";
            }
        } while (abs(max - min) + 1 < universumSize || max <= min);

        for (int i = 0; i < universumSize; i++) {
            do {
                number = (rand() % (max - min + 1) + min);
            } while (CheckingNumberInArray(elements, number));
            elements.push_back(number);
        }
        qsort(elements.data(), elements.size(), sizeof(int), compare);
        break;
    }

    size = elements.size();
}

void Universum::addUnion(MathUnion* ex) {
    for (const auto& set : sets) {
        if (set->getName() == ex->getName()) {
            std::cout << "Множество с именем " << ex->getName() << " уже существует в универсуме!" << std::endl;
            return;
        }
    }
    sets.push_back(ex);
}

std::vector<int> Universum::getAllElements() const {
    return elements;
}

int Universum::getUniversumSize() const {
    return elements.size();
}

std::string Universum::getNameUniversum() {
    return nameUniversum;
}

bool Universum::containsElement(int element) const {
    return CheckingNumberInArray(elements, element);
}

std::vector<MathUnion*> Universum::getSetsUniversum() {
    return sets;
}

std::ostream& operator<<(std::ostream& out, Universum& ex) {
    ex.print(out);
    return out;
}

void Universum::removeUnion(MathUnion* ex) {
    for (auto it = sets.begin(); it != sets.end(); ) {
        if (*it == ex) {
            it = sets.erase(it);
            break;
        }
        else {
            ++it;
        }
    }
}

void Universum::print(std::ostream& out) {
    if (sets.empty()) {
        out << "Универсум пуст!" << std::endl;
        return;
    }
    out << "Универсум '" << nameUniversum << "' содержит " << elements.size()
        << " уникальных элементов и следующие множества: " << std::endl;
    for (MathUnion* set : sets) {
        std::cout << "Множество " << set->getName() << " (размер: " << set->getSize() << ")" << std::endl;
    }

    out << "Все элементы универсума: ";
    for (int elem : elements) {
        out << elem << " ";
    }
    out << std::endl << std::endl;
}

Universum::~Universum() {
    size = 0;
    sets.clear();
    elements.clear();
    MathUnion::setUniversum(nullptr);
}