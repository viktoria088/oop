#include <stdio.h>

struct Pair
{
    int first;
    double second;
};

int check(struct Pair p)
{
    if (p.first > 0 && p.second > 0)
    {
        return 1;
    }
    printf("Не коректні значення");
    return 0;
}

void input(struct Pair *p)
{
    int f;
    double s;

    while (1)
    {
        printf("Введіть калорійність продукту на 100 грам: ");
        scanf("%d", &f);

        printf("Введіть масу продукту в кілограмах: ");
        scanf("%lf", &s);

        struct Pair vika;
        vika.first = f;
        vika.second = s;

        if (check(vika))
        {
            p->first = f;
            p->second = s;
            break;
        }
        else
        {
            printf("Помилка. Введіть додатні числа\n\n");
        }
    }
}

void output(struct Pair p)
{
    printf("Калорійність: %d ккал на 100г, Маса: %.3lf кг\n", p.first, p.second);
}

double rozrahunok(struct Pair p)
{
    return (p.second * 10.0) * p.first;
}

int compareTwo(struct Pair ob1, struct Pair ob2)
{
    double cal1 = rozrahunok(ob1);
    double cal2 = rozrahunok(ob2);

    // printf("\nЗагальна калорійність 1: %.2lf ккал\n", cal1);
    // printf("Загальна калорійність 2: %.2lf ккал\n", cal2);

    if (cal1 > cal2)
    {
        return 1;
    }
    else if (cal2 > cal1)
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
    struct Pair ob1, ob2;

    printf("Перший продукт\n");
    input(&ob1);
    output(ob1);
    double prod1 = rozrahunok(ob1);
    printf("\nЗагальна калорійність 1: %.2lf ккал\n", prod1);

    printf("\nДругий продукт\n");
    input(&ob2);
    output(ob2);
    double prod2 = rozrahunok(ob2);
    printf("\nЗагальна калорійність 2: %.2lf ккал\n", prod2);

    // printf("\nДані про продукти\n");

    printf("\nПорівняння\n");
    if (compareTwo(ob1, ob2) == 1)
    {
        printf("Калорійність першого продукту більша");
    }
    if (compareTwo(ob1, ob2) < 0)
    {
        printf("Калорійність другого продукту більша");
    }
    if (compareTwo(ob1, ob2) == 0)
    {
        printf("Калорійність першого продукту більша");
    }
    return 0;
}