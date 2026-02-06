#ifndef MATHUNION_H
#define MATHUNION_H

#include <vector>
#include <iostream>

class Universum;

template <typename T>
T CheckingValue(T* value, std::string message);

class MathUnion
{
private:
    char nameUnion;
    std::vector<int> array;
    int size;
    static Universum* currentUniversum;

    void print(std::ostream& out);
    bool validateElement(int element) const;

public:
    MathUnion();
    MathUnion(char pNameUnion);
    MathUnion(char pNameUnion, std::vector<int> pArray, int pSize);
    ~MathUnion();

    static Universum* getUniversum();
    std::vector<int> getArray() const;
    char getName() const;
    int getSize() const;

    void setArray(std::vector<int> pArray);
    void setName(char pName);
    void setSize(int pSize);
    static void setUniversum(Universum* universum);

    friend std::ostream& operator<<(std::ostream& out, MathUnion& ex);
    MathUnion& operator=(const MathUnion& other);
    MathUnion operator*(const MathUnion& other) const;
    MathUnion operator+(const MathUnion& other) const;
    MathUnion operator/(const MathUnion& other) const;
    MathUnion operator%(const MathUnion& other) const;
    MathUnion operator!() const;

    friend class Universum;
};

#endif // MATHUNION_H