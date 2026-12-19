#include "ColorVika.h"
#include <iostream>
#include <cmath>
#include <fstream>

#ifdef _WIN32
#include <windows.h>
#endif

#include <sstream>
#include <stdexcept>

ColorVika::ColorVika() : Vika()
{
    color = "білий";
    std::cout << "[Конструктор за замовчуванням ColorVika]" << std::endl;
}

ColorVika::ColorVika(int n, const Point *pts, const std::string &col) : Vika(n, pts)
{
    color = col;
    std::cout << "[Конструктор з параметрами ColorVika]" << std::endl;
}

ColorVika::ColorVika(const ColorVika &other) : Vika(other)
{
    color = other.color;
    std::cout << "[Конструктор копіювання ColorVika]" << std::endl;
}

ColorVika::~ColorVika()
{
    std::cout << "[Деструктор ColorVika]" << std::endl;
}

int ColorVika::GetCount() const
{
    return count;
}

std::string ColorVika::GetColor() const
{
    return color;
}

void ColorVika::SetColor(const std::string &col)
{
    color = col;
}

ColorVika &ColorVika::operator=(const ColorVika &other)
{
    std::cout << "[Оператор присвоєння ColorVika]" << std::endl;
    if (this != &other)
    {
        Vika::operator=(other);
        color = other.color;
    }
    return *this;
}

std::ostream &operator<<(std::ostream &out, const ColorVika &polyline)
{
    out << static_cast<const Vika &>(polyline);
    out << "Колір: " << polyline.color << "\n";
    return out;
}

std::istream &operator>>(std::istream &in, ColorVika &polyline)
{
    in >> static_cast<Vika &>(polyline);
    std::cout << "Введіть колір: ";
    in >> polyline.color;
    return in;
}

std::string ColorVika::toString() const
{
    std::ostringstream ss;
    ss << "Ламана, колір: " << color << ", вершин: " << count << ":";
    for (int i = 0; i < count; i++)
    {
        ss << " (" << points[i].x << ", " << points[i].y << ")";
    }
    return ss.str();
}

Point &ColorVika::operator[](int index)
{
    if (index < 0 || index >= count)
    {
        throw std::out_of_range("Індекс поза межами ламаної");
    }
    return points[index];
}

const Point &ColorVika::operator[](int index) const
{
    if (index < 0 || index >= count)
    {
        throw std::out_of_range("Індекс поза межами ламаної");
    }
    return points[index];
}

// ++ піднімає ламану на одну одиницю вгору (y збільшується на 1)
ColorVika &ColorVika::operator++()
{
    for (int i = 0; i < count; i++)
    {
        points[i].y += 1;
    }
    return *this;
}

ColorVika ColorVika::operator++(int)
{
    ColorVika old(*this);
    ++(*this);
    return old;
}

// -- опускає ламану на одну одиницю вниз (y зменшується на 1)
ColorVika &ColorVika::operator--()
{
    for (int i = 0; i < count; i++)
    {
        points[i].y -= 1;
    }
    return *this;
}

ColorVika ColorVika::operator--(int)
{
    ColorVika old(*this);
    --(*this);
    return old;
}

// сума довжин усіх ребер ламаної
double ColorVika::SumaDovzhynReber() const
{
    double suma = 0.0;
    for (int i = 0; i < count - 1; i++)
    {
        double dx = points[i + 1].x - points[i].x;
        double dy = points[i + 1].y - points[i].y;
        suma += std::sqrt(dx * dx + dy * dy);
    }
    return suma;
}

// якщо ламана не замкнута, додаємо в кінець копію першої точки
void ColorVika::ZamknutyLamanu()
{
    if (count == 0)
    {
        return;
    }
    if (Zamknytist(*this))
    {
        std::cout << "Ламана вже замкнута" << std::endl;
        return;
    }
    Point *newPoints = new Point[count + 1];
    for (int i = 0; i < count; i++)
    {
        newPoints[i] = points[i];
    }
    newPoints[count] = points[0];
    delete[] points;
    points = newPoints;
    count++;
}

// 1 - відносно центру координат, 2 - відносно осі Ох, 3 - відносно осі Оу
void ColorVika::Vidzerkalennia(int vybir)
{
    if (vybir < 1 || vybir > 3)
    {
        std::cout << "Невірний вибір" << std::endl;
        return;
    }
    for (int i = 0; i < count; i++)
    {
        if (vybir == 1 || vybir == 3)
        {
            points[i].x = 0 - points[i].x;
        }
        if (vybir == 1 || vybir == 2)
        {
            points[i].y = 0 - points[i].y;
        }
    }
}

// перетворює назву кольору в колір для SVG
static std::string KolirSvg(const std::string &name)
{
    if (name == "червоний" || name == "Red")
        return "red";
    if (name == "синій" || name == "Blue")
        return "blue";
    if (name == "зелений" || name == "Green")
        return "green";
    if (name == "жовтий" || name == "Yellow")
        return "orange";
    return "black";
}

// запасний варіант: записуємо ламану у файл SVG, який відкривається в браузері
void ColorVika::ZberehtySVG(const std::string &filename) const
{
    if (count == 0)
    {
        std::cout << "Ламана порожня, малювати нічого" << std::endl;
        return;
    }

    const int W = 800;
    const int H = 600;
    const int pole = 60;

    // межі ламаної, щоб вписати її у вікно
    double minX = points[0].x, maxX = points[0].x;
    double minY = points[0].y, maxY = points[0].y;
    for (int i = 1; i < count; i++)
    {
        if (points[i].x < minX)
            minX = points[i].x;
        if (points[i].x > maxX)
            maxX = points[i].x;
        if (points[i].y < minY)
            minY = points[i].y;
        if (points[i].y > maxY)
            maxY = points[i].y;
    }
    double dx = maxX - minX;
    double dy = maxY - minY;
    double scaleX = (dx > 0) ? (W - 2 * pole) / dx : 1;
    double scaleY = (dy > 0) ? (H - 2 * pole) / dy : 1;
    double scale = (scaleX < scaleY) ? scaleX : scaleY;

    std::ofstream file(filename.c_str());
    if (!file)
    {
        std::cout << "Не вдалося створити файл " << filename << std::endl;
        return;
    }

    std::string kolir = KolirSvg(color);

    file << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << W
         << "\" height=\"" << H << "\">\n";
    file << "<rect width=\"" << W << "\" height=\"" << H << "\" fill=\"white\"/>\n";

    // сама ламана
    file << "<polyline fill=\"none\" stroke=\"" << kolir << "\" stroke-width=\"3\" points=\"";
    for (int i = 0; i < count; i++)
    {
        // вісь y на екрані йде вниз, тому віднімаємо від H
        double px = pole + (points[i].x - minX) * scale;
        double py = H - pole - (points[i].y - minY) * scale;
        file << px << "," << py << " ";
    }
    file << "\"/>\n";

    // вершини з номерами
    for (int i = 0; i < count; i++)
    {
        double px = pole + (points[i].x - minX) * scale;
        double py = H - pole - (points[i].y - minY) * scale;
        file << "<circle cx=\"" << px << "\" cy=\"" << py << "\" r=\"5\" fill=\"" << kolir << "\"/>\n";
        file << "<text x=\"" << px + 8 << "\" y=\"" << py - 8 << "\" font-size=\"14\">"
             << (i + 1) << "</text>\n";
    }

    file << "</svg>\n";
    file.close();
    std::cout << "Малюнок записано у файл " << filename << std::endl;
}

#ifdef _WIN32
// перетворює назву кольору в колір для GDI
static COLORREF KolirGdi(const std::string &name)
{
    if (name == "червоний" || name == "Red")
        return RGB(255, 0, 0);
    if (name == "синій" || name == "Blue")
        return RGB(80, 120, 255);
    if (name == "зелений" || name == "Green")
        return RGB(0, 255, 0);
    if (name == "жовтий" || name == "Yellow")
        return RGB(255, 255, 0);
    return RGB(255, 255, 255);
}
#endif

// графічне зображення: малюємо ламану прямо у вікні консолі через Windows GDI
void ColorVika::Namaluvaty() const
{
    if (count == 0)
    {
        std::cout << "Ламана порожня, малювати нічого" << std::endl;
        return;
    }

#ifdef _WIN32
    HWND hwnd = GetConsoleWindow();
    if (hwnd == NULL)
    {
        std::cout << "Немає вікна консолі" << std::endl;
        return;
    }
    HDC dc = GetDC(hwnd);

    // розмір вікна консолі
    RECT rect;
    GetClientRect(hwnd, &rect);
    int W = rect.right - rect.left;
    int H = rect.bottom - rect.top;
    int pole = 60;

    // межі ламаної, щоб вписати її у вікно
    double minX = points[0].x, maxX = points[0].x;
    double minY = points[0].y, maxY = points[0].y;
    for (int i = 1; i < count; i++)
    {
        if (points[i].x < minX)
            minX = points[i].x;
        if (points[i].x > maxX)
            maxX = points[i].x;
        if (points[i].y < minY)
            minY = points[i].y;
        if (points[i].y > maxY)
            maxY = points[i].y;
    }
    double dx = maxX - minX;
    double dy = maxY - minY;
    double scaleX = (dx > 0) ? (W - 2 * pole) / dx : 1;
    double scaleY = (dy > 0) ? (H - 2 * pole) / dy : 1;
    double scale = (scaleX < scaleY) ? scaleX : scaleY;

    // перо і пензель кольору ламаної
    COLORREF kolir = KolirGdi(color);
    HPEN pen = CreatePen(PS_SOLID, 3, kolir);
    HBRUSH brush = CreateSolidBrush(kolir);
    HGDIOBJ oldPen = SelectObject(dc, pen);
    HGDIOBJ oldBrush = SelectObject(dc, brush);

    for (int i = 0; i < count; i++)
    {
        // вісь y на екрані йде вниз, тому віднімаємо від H
        int px = pole + (int)((points[i].x - minX) * scale);
        int py = H - pole - (int)((points[i].y - minY) * scale);

        if (i == 0)
            MoveToEx(dc, px, py, NULL);
        else
            LineTo(dc, px, py);

        Ellipse(dc, px - 4, py - 4, px + 4, py + 4);
    }

    // повертаємо старі інструменти й звільняємо ресурси
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
    ReleaseDC(hwnd, dc);
#else
    std::cout << "Малювання через GDI працює тільки у Windows" << std::endl;
#endif
}