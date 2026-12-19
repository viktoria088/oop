#include "container.h"

TContainer::TContainer(const std::vector<double>& v) : data(v) {}

TContainer::~TContainer() {}

std::ostream& operator<<(std::ostream& out, const TContainer& c)
{
    for (double x : c.data)
        out << x << " ";
    return out;
}

std::istream& operator>>(std::istream& in, TContainer& c)
{
    int n;
    std::cout << "Кількість елементів: ";
    in >> n;
    c.data.resize(n);
    for (int i = 0; i < n; i++)
    {
        std::cout << "Елемент " << i + 1 << ": ";
        in >> c.data[i];
    }
    return in;
}