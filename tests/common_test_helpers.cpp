// tests/common_test_helpers.cpp
#include "common_test_helpers.h"
#include <iostream>
#include <sstream>

CaptureCout::CaptureCout() : old(std::cout.rdbuf(buffer.rdbuf())) {}
std::string CaptureCout::str() { return buffer.str(); }
CaptureCout::~CaptureCout() { std::cout.rdbuf(old); }

SimulateCin::SimulateCin(const std::string& data) : input(data), old(std::cin.rdbuf(input.rdbuf())) {}
SimulateCin::~SimulateCin() { std::cin.rdbuf(old); }