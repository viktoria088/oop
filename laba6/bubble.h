#pragma once
#include "container.h"

class TBubble : public TContainer
{
public:
    TBubble(const std::vector<double>& v = {});

    void sort() override;
    double norma() const override;
};