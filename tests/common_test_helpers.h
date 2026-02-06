// tests/common_test_helpers.h
#pragma once

#include <sstream>
#include <iostream>
#include <vector>
#include <string>

// Вспомогательный класс для захвата вывода
class CaptureCout {
    std::stringstream buffer;
    std::streambuf* old;
public:
    CaptureCout();
    std::string str();
    ~CaptureCout();
};

// Вспомогательный класс для симуляции ввода
class SimulateCin {
    std::stringstream input;
    std::streambuf* old;
public:
    SimulateCin(const std::string& data);
    ~SimulateCin();
};

// Объявление функций из Universum.cpp
template <typename T>
T CheckingValue(T* value, std::string message);

bool CheckingNumberInArray(std::vector<int> array, int number);