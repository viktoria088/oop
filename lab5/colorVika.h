#ifndef ColorVika_h
#define ColorVika_h

#include "Vikt.h"
#include <string>

class ColorVika : public Vika
{
private:
    std::string color;

public:
    ColorVika();
    ColorVika(int n, const Point *pts, const std::string &col);
    ColorVika(const ColorVika &other);
    ~ColorVika();

    int GetCount() const;
    std::string GetColor() const;
    void SetColor(const std::string &col);

    ColorVika &operator=(const ColorVika &other);

    std::string toString() const;

    double SumaDovzhynReber() const;
    void ZamknutyLamanu();
    void Vidzerkalennia(int vybir);

    void Namaluvaty() const;
    void ZberehtySVG(const std::string &filename) const;

    Point &operator[](int index);
    const Point &operator[](int index) const;

    ColorVika &operator++();
    ColorVika operator++(int);
    ColorVika &operator--();
    ColorVika operator--(int);

    friend std::ostream &operator<<(std::ostream &out, const ColorVika &polyline);
    friend std::istream &operator>>(std::istream &in, ColorVika &polyline);
};

#endif