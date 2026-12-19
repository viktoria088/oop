#include <iostream>
#include <cstdio>
#include <cmath>

struct ConeStruct
{
    double hight, radius;
};

class ConeClass
{
private:
    ConeStruct data;

public:
    void init(double r, double h);
    void input();
    void output() const;
    char *toPChar() const;

    void setRadius(double r);
    void setHeight(double h);
    double getRadius() const;
    double getHeight() const;
};

void ConeClass::init(double r, double h)
{
    data.radius = r;
    data.hight = h;
}

void ConeClass::input()
{
    std::cout << "Введіть висоту конуса: ";
    std::cin >> data.hight;

    std::cout << "Введіть радіус конуса: ";
    std::cin >> data.radius;
}

void ConeClass::output() const
{
    std::cout << "Висота: " << data.hight << "\n";
    std::cout << "Радіус: " << data.radius << "\n";
}

char *ConeClass::toPChar() const
{
    char *str = new char[100];
    sprintf(str, "Cone hight = %lf, cone radius = %lf", data.hight, data.radius);
    return str;
}

void ConeClass::setRadius(double r)
{
    data.radius = r;
}

void ConeClass::setHeight(double h)
{
    data.hight = h;
}

double ConeClass::getRadius() const
{
    return data.radius;
}

double ConeClass::getHeight() const
{
    return data.hight;
}

double baseArea(const ConeClass &c)
{
    const double PI = 3.1415926535;
    return PI * c.getRadius() * c.getRadius();
}

double volume(const ConeClass &c)
{
    return (baseArea(c) * c.getHeight()) / 3.0;
}

double angle(const ConeClass &c)
{
    const double PI = 3.1415926535;
    return (2 * atan(c.getRadius() / c.getHeight())) * (180 / PI);
}

int compareTwo(const ConeClass &c1, const ConeClass &c2)
{
    if (volume(c1) > volume(c2))
    {
        return 1;
    }
    else if (volume(c1) < volume(c2))
    {
        return -1;
    }
    else
    {
        return 0;
    }
}

int main()
{
    ConeClass c1;
    ConeClass c2;

    c1.input();
    std::cout << "Перший конус:\n";
    c1.output();

    char *str = c1.toPChar();
    std::cout << "Рядок toPChar: " << str << "\n";
    delete[] str;

    std::cout << "Площа основи c1: " << baseArea(c1) << "\n";
    std::cout << "Об'єм c1: " << volume(c1) << "\n";
    std::cout << "Кут при вершині: " << angle(c1) << "\n";

    double new_r, new_h;
    std::cout << "Введіть новий радіус для c1: ";
    std::cin >> new_r;
    c1.setRadius(new_r);

    std::cout << "Введіть нову висоту для c1: ";
    std::cin >> new_h;
    c1.setHeight(new_h);

    std::cout << "c1 після оновлення значень:\n";
    c1.output();

    c2.init(5.0, 12.0);
    std::cout << "Другий конус c2:\n";
    c2.output();

    int cmp = compareTwo(c1, c2);
    if (cmp == 1)
    {
        std::cout << "c1 більший за c2\n";
    }
    else if (cmp == -1)
    {
        std::cout << "c1 менший за c2\n";
    }
    else
    {
        std::cout << "об'єми c1 і c2 однакові\n";
    }

    return 0;
}