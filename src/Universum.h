#ifndef UNIVERSUM_H
#define UNIVERSUM_H

#include <vector>
#include <string>
#include <iostream>

class MathUnion;

bool CheckingNumberInArray(std::vector<int> array, int number);

class Universum
{
private:
    std::string nameUniversum;
    std::vector<MathUnion*> sets;
    std::vector<int> elements;
    int size = 0;

    void print(std::ostream& out);

public:
    Universum(std::string pNameUniversum);
    void fillUniversum();
    void addUnion(MathUnion* ex);
    std::vector<int> getAllElements() const;
    int getUniversumSize() const;
    std::string getNameUniversum();
    std::vector<MathUnion*> getSetsUniversum();
    bool containsElement(int element) const;
    void removeUnion(MathUnion* ex);

    friend std::ostream& operator<<(std::ostream& out, Universum& ex);
    ~Universum();
};

#endif // UNIVERSUM_H