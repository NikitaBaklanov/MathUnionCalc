#include "MathUnion.h"
#include "Universum.h"
#include <sstream>
#include <string>
#include <cstdlib>
#include <ctime>

Universum* MathUnion::currentUniversum = nullptr;

bool MathUnion::validateElement(int element) const {
    if (currentUniversum == nullptr) {
        std::cout << "Ошибка: универсум не задан!" << std::endl;
        return false;
    }

    if (!currentUniversum->containsElement(element)) {
        std::cout << "Ошибка: элемент " << element << " не принадлежит универсуму!" << std::endl;
        return false;
    }

    return true;
}

int compare1(const void* a, const void* b) {
    int arg1 = *static_cast<const int*>(a);
    int arg2 = *static_cast<const int*>(b);
    if (arg1 < arg2) return -1;
    if (arg1 > arg2) return 1;
    return 0;
}

MathUnion::MathUnion() {
    size = 0;
    nameUnion = '0';
}

MathUnion::MathUnion(char pNameUnion) : nameUnion(pNameUnion), size(0)
{
    if (currentUniversum == nullptr) {
        std::cout << "Ошибка: универсум не создан! Сначала создайте универсум." << std::endl;
        return;
    }

    std::cout << "Создание множества " << nameUnion << std::endl;
    size = CheckingValue<int>(&size, "Введите размер множества: ");

    if (size > currentUniversum->getUniversumSize()) {
        std::cout << "Ошибка: размер множества не может превышать размер универсума ("
            << currentUniversum->getUniversumSize() << " элементов)" << std::endl;
        size = 0;
        return;
    }
    if (size < 1) {
        std::cout << "Ошибка: размер множества не может быть меньше 1" << std::endl;
        size = 0;
        return;
    }

    int choose = 0;
    int number = 0;
    int i = 0;
    std::cout << "Выберите способ заполнения множества:\n1) Ручное заполнение\n2) С помощью ГСЧ\n";
    do {
        choose = CheckingValue(&choose, "");
    } while (!(choose >= 1 && choose <= 2));

    std::vector<int> universumElements = currentUniversum->getAllElements();

    switch (choose) {
    case 1:
        i = 0;
        std::cout << "Вводите элементы множества (должны принадлежать универсуму):\n";
        std::cout << "Элементы универсума: ";
        for (int elem : universumElements) {
            std::cout << elem << " ";
        }
        std::cout << std::endl;

        do {
            number = CheckingValue(&number, "");
            if (!validateElement(number)) {
                continue;
            }
            if (!CheckingNumberInArray(array, number)) {
                array.push_back(number);
                i++;
            }
        } while (i < size);
        qsort(array.data(), array.size(), sizeof(int), compare1);
        break;
    case 2:
        i = 0;
        srand(time(NULL));
        do {
            int randomIndex = rand() % universumElements.size();
            number = universumElements[randomIndex];
            if (!CheckingNumberInArray(array, number)) {
                array.push_back(number);
                i++;
            }  
        } while (i < size);
        std::cout << "Множество заполнено случайными элементами из универсума" << std::endl;
        qsort(array.data(), array.size(), sizeof(int), compare1);
        break;
    }
}

MathUnion::MathUnion(char pNameUnion, std::vector<int> pArray, int pSize) :
    nameUnion(pNameUnion), array(pArray), size(pSize) {
    if (currentUniversum != nullptr) {
        std::vector<int> validElements;
        for (int i = 0; i < array.size(); i++) {
            if (currentUniversum->containsElement(array[i])) {
                validElements.push_back(array[i]);
            }
        }
        array = validElements;
        size = array.size();

        std::vector<int> uniqueElements;
        for (int i = 0; i < array.size(); i++) {
            bool isDuplicate = false;
            for (int j = 0; j < uniqueElements.size(); j++) {
                if (array[i] == uniqueElements[j]) {
                    isDuplicate = true;
                    break;
                }
            }
            if (!isDuplicate) {
                uniqueElements.push_back(array[i]);
            }
        }
        array = uniqueElements;
        size = array.size();
    }
}

MathUnion::~MathUnion() {
    array.clear();
    size = 0;
}

Universum* MathUnion::getUniversum() {
    return currentUniversum;
}

std::vector<int> MathUnion::getArray() const {
    return array;
}

char MathUnion::getName() const {
    return nameUnion;
}

int MathUnion::getSize() const { return size; }

void MathUnion::setArray(std::vector<int> pArray) {
    if (currentUniversum != nullptr) {
        std::vector<int> validArray;
        for (int element : pArray) {
            if (currentUniversum->containsElement(element) &&
                !CheckingNumberInArray(validArray, element)) {
                validArray.push_back(element);
            }
        }
        array = validArray;
        size = array.size();
    }
    else {
        array = pArray;
        size = array.size();
    }
}

void MathUnion::setName(char pName) {
    nameUnion = pName;
}

void MathUnion::setSize(int pSize) {
    size = pSize;
}

void MathUnion::setUniversum(Universum* universum) {
    currentUniversum = universum;
}

void MathUnion::print(std::ostream& out) {
    out << "Множество " << nameUnion << " включает в себя: ";
    for (int i = 0; i < size; i++) {
        out << array[i] << ' ';
    }
    out << std::endl;
}

std::ostream& operator<<(std::ostream& out, MathUnion& ex) {
    ex.print(out);
    return out;
}

MathUnion& MathUnion::operator=(const MathUnion& other) {
    if (this != &other) {
        this->setArray(other.getArray());
        this->setName(other.getName());
        this->setSize(other.getSize());
    }
    return *this;
}

MathUnion MathUnion::operator*(const MathUnion& other) const {
    std::vector<int> resultElements;
    std::vector<int> firstArray = this->getArray();
    std::vector<int> secondArray = other.getArray();

    for (int i = 0; i < firstArray.size(); i++) {
        for (int j = 0; j < secondArray.size(); j++) {
            if (firstArray[i] == secondArray[j] && !CheckingNumberInArray(resultElements, firstArray[i])) {
                resultElements.push_back(firstArray[i]);
            }
        }
    }
    return MathUnion('T', resultElements, resultElements.size());
}

MathUnion MathUnion::operator+(const MathUnion& other) const {
    std::vector<int> resultElements;
    std::vector<int> firstArray = this->getArray();
    std::vector<int> secondArray = other.getArray();

    for (int i = 0; i < firstArray.size(); i++) {
        if (!CheckingNumberInArray(resultElements, firstArray[i])) {
            resultElements.push_back(firstArray[i]);
        }
    }
    for (int i = 0; i < secondArray.size(); i++) {
        if (!CheckingNumberInArray(resultElements, secondArray[i])) {
            resultElements.push_back(secondArray[i]);
        }
    }
    return MathUnion('T', resultElements, resultElements.size());
}

MathUnion MathUnion::operator/(const MathUnion& other) const {
    std::vector<int> resultElements;
    std::vector<int> firstArray = this->getArray();
    std::vector<int> secondArray = other.getArray();

    for (int i = 0; i < firstArray.size(); i++) {
        bool found = false;
        for (int j = 0; j < secondArray.size(); j++) {
            if (firstArray[i] == secondArray[j]) {
                found = true;
                break;
            }
        }
        if (!found && !CheckingNumberInArray(resultElements, firstArray[i])) {
            resultElements.push_back(firstArray[i]);
        }
    }
    return MathUnion('T', resultElements, resultElements.size());
}

MathUnion MathUnion::operator%(const MathUnion& other) const {
    MathUnion diff1 = *this / other;
    MathUnion diff2 = other / *this;
    return diff1 + diff2;
}

MathUnion MathUnion::operator!() const {
    if (currentUniversum == nullptr) {
        std::cout << "Ошибка: универсум не задан!" << std::endl;
        return MathUnion('E');
    }

    std::vector<int> universumElements = currentUniversum->getAllElements();
    std::vector<int> complementElements;

    for (int elem : universumElements) {
        if (!CheckingNumberInArray(this->array, elem)) {
            complementElements.push_back(elem);
        }
    }

    return MathUnion('T', complementElements, complementElements.size());
}