// LR.13.2.2.cpp
// Татарський Василь Петрович
// Лабораторна робота №13.2.2
// Директиви процесора
// Варіант 26

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <windows.h>

#define PI              3.14159265358979323846
#define DEG_TO_RAD(d)   ((d) * PI / 180.0)
#define COSD(d)         cos(DEG_TO_RAD(d))
#define COS_SUM(a,b,c)  (COSD(a) + COSD(b) + COSD(c))
#define CHECK_INEQ(s)   ((s) <= 1.5 + 1e-9)
#define IS_TRIANGLE(a,b,c) \
    ((a) > 0 && (b) > 0 && (c) > 0 && fabs((a)+(b)+(c) - 180.0) < 1e-4)

#define PRINT_COS(label, angle) \
    printf("  cos(%s) = cos(%.2f) = %.6f\n", label, angle, COSD(angle))

#define PRINT_RESULT(sum) \
    do { \
        printf("\n  cosA + cosB + cosC = %.6f\n", sum); \
        printf("  3/2                = 1.500000\n"); \
        if (CHECK_INEQ(sum)) \
            puts("  Нерівність ВИКОНУЄТЬСЯ: cosA+cosB+cosC <= 3/2 [OK]"); \
        else \
            puts("  Нерівність НЕ виконується!"); \
    } while(0)

double cosSum(double A, double B, double C)
{
    return COS_SUM(A, B, C);
}

int checkInequality(double A, double B, double C)
{
    return CHECK_INEQ(cosSum(A, B, C));
}

int isTriangle(double A, double B, double C)
{
    return IS_TRIANGLE(A, B, C);
}

#ifndef UNIT_TEST

#define SHOW_EQUILATERAL_DEMO

int main(void)
{
    double A, B, C, sum;
    char repeat;

    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

#ifdef SHOW_EQUILATERAL_DEMO
    puts("--- Демо: рівносторонній трикутник (A=B=C=60) ---");
    puts("    (найбільше можливе значення суми косинусів = 3/2)");
    PRINT_COS("A", 60.0);
    PRINT_COS("B", 60.0);
    PRINT_COS("C", 60.0);
    PRINT_RESULT(cosSum(60.0, 60.0, 60.0));
    puts("");
#endif

    do
    {
        printf("Введіть кути трикутника A, B, C (у градусах): ");
        scanf_s("%lf %lf %lf", &A, &B, &C);

        if (!isTriangle(A, B, C))
        {
            printf("  Помилка: %.2f + %.2f + %.2f = %.2f != 180 градусів\n",
                A, B, C, A + B + C);
            puts("  Введені кути не утворюють трикутник. Спробуйте ще раз.\n");

            printf("Повторити? (y/n): ");
            while (getchar() != '\n');
            repeat = (char)getchar();
            puts("");
            continue;
        }

        puts("\n--- Обчислення ---");
        PRINT_COS("A", A);
        PRINT_COS("B", B);
        PRINT_COS("C", C);

        sum = cosSum(A, B, C);
        PRINT_RESULT(sum);

        printf("\n  Різниця (3/2 - сума) = %.6f\n", 1.5 - sum);

#ifdef SHOW_EQUILATERAL_DEMO
        printf("\n--- Тип трикутника ---\n");
        if (fabs(A - 90.0) < 1e-4 || fabs(B - 90.0) < 1e-4 || fabs(C - 90.0) < 1e-4)
            puts("  Прямокутний");
        else if (A > 90.0 || B > 90.0 || C > 90.0)
            puts("  Тупокутний");
        else
            puts("  Гостокутний");
#endif

        printf("\nПовторити? (y/n): ");
        while (getchar() != '\n');
        repeat = (char)getchar();
        puts("");

    } while (repeat == 'y' || repeat == 'Y');

    puts("Кінець програми.");
    return 0;
}

#endif