#include <iostream>
#include <cstdio>
#include <cmath>

struct Cone
{
    double hight, radius;
};

void init(Cone &c, double r, double h)
{
    c.hight = h;
    c.radius = r;
}

void input(Cone &c)
{
    std::cout << "Введіть висоту конуса: ";
    std::cin >> c.hight;

    std::cout << "Введіть радіус конуса: ";
    std::cin >> c.radius;
}

void output(const Cone &c)
{
    std::cout << "Висота: " << c.hight << "\n";
    std::cout << "Радіус: " << c.radius << "\n";
}

char *toPChar(const Cone &c)
{
    char *str = new char[100];
    sprintf(str, "Cone hight = %lf, cone radius = %lf", c.hight, c.radius);
    return str;
}

double baseArea(const Cone &c)
{
    const double PI = 3.14159;
    return PI * c.radius * c.radius;
}

double volume(const Cone &c)
{
    return (baseArea(c) * c.hight) / 3.0;
}

double angle(const Cone &c)
{
    return 2 * atan(c.hight / c.radius);
}

int compareTwo(Cone &c1, Cone &c2)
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
void setRadius(Cone &c, double new_r)
{
    c.radius += new_r;
    if (c.radius < 0)
    {
        c.radius = 0;
    }
}

void setHeight(Cone &c, double new_h)
{
    c.hight += new_h;
    if (c.hight < 0)
    {
        c.hight = 0;
    }
}

int main()
{
    Cone c1;
    Cone c2;

    input(c1);
    std::cout << "Перший конус:\n";
    output(c1);

    char *str = toPChar(c1);
    std::cout << "Рядок toPChar: " << str << "\n";
    delete[] str;

    std::cout << "Площа основи c1: " << baseArea(c1) << "\n";
    std::cout << "Об'єм c1: " << volume(c1) << "\n";
    std::cout << "Кут при вершині: " << angle(c1) << "\n";

    double new_r, new_h;
    std::cout << "\nВведіть на скільки хочете змінити радіус c1: ";
    std::cin >> new_r;
    setRadius(c1, new_r);

    std::cout << "Введіть на скільки ви хочете змінити висоту для c1: ";
    std::cin >> new_h;
    setHeight(c1, new_h);

    std::cout << "\nc1 після оновлення значень:\n";
    output(c1);

    init(c2, 5.0, 12.0);
    std::cout << "Другий конус c2:\n";
    output(c2);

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