#pragma once
#include "container.h"

class TChoice : public TContainer
{
public:
    TChoice(const std::vector<double>& v = {});

    void sort() override;
    double norma() const override;
};
