#include "bubble.h"
#include <cmath>

TBubble::TBubble(const std::vector<double>& v) : TContainer(v) {}

void TBubble::sort()
{
    int n = data.size();
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (data[j] > data[j + 1])
            {
                double tmp = data[j];     
                data[j] = data[j + 1];
                data[j + 1] = tmp;
            }
}

double TBubble::norma() const
{
    double s = 0;
    for (double x : data)
        s += x;
    return s >= 0 ? std::sqrt(s) : 0;
}