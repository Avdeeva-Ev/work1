#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include <math.h>
 
/**
 * @brief Считывает с клавиатуры вещественное число
 * @return Считанное значение
 */
double getValue();
 
/**
 * @brief Вычисляет сумму ряда с заданной точностью e для заданного x
 * @param e Точность вычисления
 * @param x Аргумент функции
 * @return Сумма элементов, пока очередной член ряда не станет меньше e
 */
double sumE(const double e, const double x);
 
/**
 * @brief Вычисляет коэффицент для i шага ряда
 * @param x Аргумент функции
 * @param i Индекс шага
 * @return Значение коэффицента
 */
double getCoef(const double x, const int i);
 
/**
 * @brief Проверяет, является ли точность e положительной
 * @param e проверяемое значение точности
 */
void checkE(const double e);
 
/**
 * @brief Проверяет корректность шага h (чтобы не было зацикливания)
 * @param a Начало интервала
 * @param b Конец интервала
 * @param h Шаг табулирования
 */
void checkH(const double a, const double b, const double h);

/**
 * @brief Проверяет корректность 
 * @param a Начало интервала
 * @param b Конец интервала
 * @param h Шаг табулирования
 * @param e значение точности
 */
void ABH(const double a, const double b, const double h, const double e);

int main()
{
    printf("Введите a: \n");
    const double a = getValue();
 
    printf("Введите b: \n");
    const double b = getValue();
 
    printf("Введите h: \n");
    const double h = getValue();
 
    printf("Введите e: \n");
    const double e = getValue();
 
    checkE(e);
    checkH(a, b, h);
 
    printf("|    x    |  y=3**x |   Sum   |\n");
    ABH(a,b,h,e);
    return 0;
}
 
double sumE(const double e, const double x)
{
    double a = 1.0;
    double result = 0.0;

    for (int i = 0; fabs(pow(3,x)-result) >= e - DBL_EPSILON; i++)
    {
        result += a;
        a *= getCoef(x, i);
    }

    return result;
}
 
double getCoef(const double x, const int i)
{
    return (log(3.0) * x) / (i + 1);
}
 
double getValue()
{
    double value = 0;
    if (scanf("%lf", &value) != 1)
    {
        printf("Ошибка ввода\n");
        exit(1);
    }
    return value;
}
 
void checkE(const double e)
{
    if (e <= 0)
    {
        printf("Точность e должна быть > 0\n");
        exit(1);
    }
}
 
void checkH(const double a, const double b, const double h)
{
    if (h <= 0 || a > b) 
    {
        printf("Ошибка: неверный шаг h\n");
        exit(1);
    }
}

void ABH(const double a, const double b, const double h, const double e)
{
   for (double x = a; x <= b + DBL_EPSILON; x += h)
    {
        double y = pow(3.0, x);
        double s = sumE(e, x);


    printf("| %7.4lf | %7.4lf | %7.4lf |\n", x, y, s);
    } 
}
