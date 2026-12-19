#pragma once
#include <iostream>
#include <vector>

class TContainer
{
protected:
    std::vector<double> data;

public:
    TContainer(const std::vector<double>& v = {});
    virtual ~TContainer();

    virtual void sort() = 0;
    virtual double norma() const = 0;

    friend std::ostream& operator<<(std::ostream& out, const TContainer& c);
    friend std::istream& operator>>(std::istream& in, TContainer& c);
};