// tests/mathunion_test.cpp
#include "pch.h"
#include "common_test_helpers.h"
#include "../src/MathUnion.h"
#include "../src/Universum.h"
#include <sstream>

TEST(MathUnionTest, ConstructorAndBasicOperations) {
    // Для создания MathUnion нужен универсум
    // Создаем универсум и заполняем его
    std::string input = "1\n3\n10\n20\n30\n";
    SimulateCin sim(input);

    Universum univ("Test");
    univ.fillUniversum();

    // Теперь создаем множество
    std::string input2 = "2\n1\n10\n20\n";
    SimulateCin sim2(input2);

    MathUnion set('A');
    EXPECT_EQ(set.getSize(), 2);
    EXPECT_EQ(set.getName(), 'A');
}

TEST(MathUnionTest, MathUnionWithEmptyArray) {
    std::vector<int> emptyArr;
    MathUnion emptySet('E', emptyArr, 0);
    EXPECT_EQ(emptySet.getSize(), 0);
    EXPECT_TRUE(emptySet.getArray().empty());
}

TEST(MathUnionTest, SetUniversum) {
    Universum* univ = new Universum("Test");
    MathUnion::setUniversum(univ);
    EXPECT_EQ(MathUnion::getUniversum(), univ);

    // Очистка
    MathUnion::setUniversum(nullptr);
    delete univ;
}

TEST(MathUnionTest, SetOperations) {
    // Создаем универсум
    std::string input = "1\n5\n1\n2\n3\n4\n5\n";
    SimulateCin sim(input);
    Universum univ("Test");
    univ.fillUniversum();

    // Создаем два множества
    std::vector<int> arr1 = { 1, 2, 3 };
    std::vector<int> arr2 = { 3, 4, 5 };

    MathUnion set1('A', arr1, 3);
    MathUnion set2('B', arr2, 3);

    // Пересечение
    MathUnion intersection = set1 * set2;
    std::vector<int> inter = intersection.getArray();
    EXPECT_EQ(inter.size(), 1);
    EXPECT_EQ(inter[0], 3);

    // Объединение
    MathUnion unionSet = set1 + set2;
    std::vector<int> uni = unionSet.getArray();
    EXPECT_EQ(uni.size(), 5);

    // Разность
    MathUnion difference = set1 / set2;
    std::vector<int> diff = difference.getArray();
    EXPECT_EQ(diff.size(), 2); // 1, 2
}

TEST(MathUnionTest, AssignmentOperator) {
    std::string input = "1\n3\n10\n20\n30\n";
    SimulateCin sim(input);
    Universum univ("Test");
    univ.fillUniversum();

    std::vector<int> arr = { 10, 20 };
    MathUnion set1('A', arr, 2);
    MathUnion set2('B');

    set2 = set1;
    EXPECT_EQ(set2.getSize(), 2);
    EXPECT_EQ(set2.getArray().size(), 2);
}

TEST(SetOperationsTest, EmptySetOperations) {
    std::string input = "1\n3\n1\n2\n3\n";
    SimulateCin sim(input);
    Universum univ("Test");
    univ.fillUniversum();

    std::vector<int> emptyArr;
    std::vector<int> nonEmptyArr = { 1, 2 };

    MathUnion emptySet('E', emptyArr, 0);
    MathUnion nonEmptySet('N', nonEmptyArr, 2);

    // Пересечение с пустым множеством
    MathUnion inter = emptySet * nonEmptySet;
    EXPECT_EQ(inter.getSize(), 0);

    // Объединение с пустым множеством
    MathUnion uni = emptySet + nonEmptySet;
    EXPECT_EQ(uni.getSize(), 2);

    // Разность с пустым множеством
    MathUnion diff = nonEmptySet / emptySet;
    EXPECT_EQ(diff.getSize(), 2);
}

TEST(DuplicatesTest, NoDuplicatesInSet) {
    std::string input = "1\n5\n1\n2\n3\n4\n5\n";
    SimulateCin sim(input);
    Universum univ("Test");
    univ.fillUniversum();

    std::vector<int> arrWithDuplicates = { 1, 2, 2, 3, 3 };
    MathUnion set('D', arrWithDuplicates, 5);

    // Дубликаты должны быть удалены
    EXPECT_EQ(set.getSize(), 3); // 1, 2, 3
    EXPECT_EQ(set.getArray().size(), 3);
}

TEST(SetOperationsTest, SymmetricDifference) {
    std::string input = "1\n6\n1\n2\n3\n4\n5\n6\n";
    SimulateCin sim(input);
    Universum univ("Test");
    univ.fillUniversum();

    std::vector<int> arr1 = { 1, 2, 3 };
    std::vector<int> arr2 = { 3, 4, 5 };

    MathUnion set1('A', arr1, 3);
    MathUnion set2('B', arr2, 3);

    MathUnion symDiff = set1 % set2;
    std::vector<int> result = symDiff.getArray();

    // Симметрическая разность {1,2,3} и {3,4,5} = {1,2,4,5}
    EXPECT_EQ(result.size(), 4);

    // Проверяем наличие элементов
    EXPECT_TRUE(CheckingNumberInArray(result, 1));
    EXPECT_TRUE(CheckingNumberInArray(result, 2));
    EXPECT_TRUE(CheckingNumberInArray(result, 4));
    EXPECT_TRUE(CheckingNumberInArray(result, 5));
    EXPECT_FALSE(CheckingNumberInArray(result, 3));
}

TEST(SubsetTest, BasicSubsetCheck) {
    std::vector<int> arr1 = { 1, 2, 3, 4, 5 };
    std::vector<int> arr2 = { 2, 3, 4 };

    // Создаем универсум
    std::string input = "1\n5\n1\n2\n3\n4\n5\n";
    SimulateCin sim(input);
    Universum univ("Test");
    univ.fillUniversum();

    MathUnion set1('A', arr1, 5);
    MathUnion set2('B', arr2, 3);

    // Проверяем, что все элементы set2 есть в set1
    bool isSubset = true;
    for (int elem : arr2) {
        if (!CheckingNumberInArray(arr1, elem)) {
            isSubset = false;
            break;
        }
    }
    EXPECT_TRUE(isSubset);
}

TEST(EdgeCasesTest, ElementOutsideUniversum) {
    std::string input = "1\n3\n10\n20\n30\n";
    SimulateCin sim(input);

    Universum univ("Test");
    univ.fillUniversum();

    // Пытаемся создать множество с элементом, которого нет в универсуме
    std::vector<int> arr = { 10, 40 }; // 40 нет в универсуме
    MathUnion set('X', arr, 2);

    // Элемент 40 должен быть отфильтрован
    std::vector<int> result = set.getArray();
    EXPECT_EQ(result.size(), 1);
    EXPECT_EQ(result[0], 10);
}