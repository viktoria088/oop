#include "choice.h"

TChoice::TChoice(const std::vector<double>& v) : TContainer(v) {}

void TChoice::sort()
{
    for (int end = data.size() - 1; end > 0; end--)
    {
        int imax = 0;
        for (int i = 1; i <= end; i++)
            if (data[i] > data[imax])
                imax = i;

        double tmp = data[imax];          
        data[imax] = data[end];
        data[end] = tmp;
    }
}

double TChoice::norma() const
{
    if (data.empty())
        return 0;
    double s = 0;
    for (double x : data)
        s += x;
    return s / data.size();
}