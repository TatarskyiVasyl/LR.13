#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>

#define SQR(a)          ((a) * (a))
#define ABS(a)          ((a) >= 0 ? (a) : -(a))
#define MAX(a, b)       ((a) > (b) ? (a) : (b))
#define MIN(a, b)       ((a) < (b) ? (a) : (b))

#define PRINT_FLOAT(label, val) printf("  %-20s = %.4f\n", label, (float)(val))

double computeW(double x, double y, double z)
{
    if (z > 1)
    {
        double term1 = SQR(x - z);
        double term2 = x - y;
        return MAX(term1, term2);
    }
    else
    {
        double term1 = x - y;
        double term2 = y - z;
        return MIN(term1, term2);
    }
}

#ifndef UNIT_TEST

int main(void)
{
    double x, y, z, w;
    char repeat;

    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    do
    {
        printf("Введіть x: ");
        scanf_s("%lf", &x);

        printf("Введіть y: ");
        scanf_s("%lf", &y);

        printf("Введіть z: ");
        scanf_s("%lf", &z);

        printf("\n--- Вхідні дані ---\n");
        PRINT_FLOAT("x", x);
        PRINT_FLOAT("y", y);
        PRINT_FLOAT("z", z);
        puts("");

        w = computeW(x, y, z);

        if (z > 1)
        {
            puts("--- Обчислення (z > 1) ---");
            PRINT_FLOAT("(x-z)^2", SQR(x - z));
            PRINT_FLOAT("x-y", x - y);
            PRINT_FLOAT("w = max(...)", w);
        }
        else
        {
            puts("--- Обчислення (z <= 1) ---");
            PRINT_FLOAT("x-y", x - y);
            PRINT_FLOAT("y-z", y - z);
            PRINT_FLOAT("w = min(...)", w);
        }

        printf("\n  Результат: w = %.4f\n", w);

        printf("\nПовторити? (y/n): ");
        while (getchar() != '\n');
        repeat = (char)getchar();
        puts("");

    } while (repeat == 'y' || repeat == 'Y');

    puts("Кінець програми.");
    return 0;
}

#endif 