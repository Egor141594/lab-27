#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
typedef unsigned long long U;
int power_of_two(int n)
{
    if (!n) return 1;
    return 2 * power_of_two(n - 1);
}
int sum(int n)
{
    if (n < 10) return n;
    return n % 10 + sum(n / 10);
}
U product(int n)
{
    if (n < 10) return (U)n;
    return (n % 10) * product(n / 10);
}
U reverse(int n, U r)
{
    if (!n) return r;
    return reverse(n / 10, 10 * r + n % 10);
}
void convert(int n, int base)
{
    if (n >= base) convert(n / base, base);
    putchar("0123456789ABCDEF"[n % base]);
}
long long pairs(int n)
{
    if (n < 2) return 0;
    return (long long)(n - 1) * n + pairs(n - 1);
}
double series(int n)
{
    if (!n) return 0;
    return 1.0 / n + series(n - 1);
}
long long squares(int n)
{
    if (!n) return 0;
    return (long long)n * n + squares(n - 1);
}
int progression(int n)
{
    if (!n) return 0;
    return n + progression(n - 1);
}
U choose(int n, int k)
{
    static U c[68][68];
    if (!k || k == n) return 1;
    if (!c[n][k]) c[n][k] = choose(n - 1, k - 1) + choose(n - 1, k);
    return c[n][k];
}
int ways(int n)
{
    if (n < 0) return 0;
    if (!n) return 1;
    return ways(n - 1) + ways(n - 2) + ways(n - 3);
}
int brackets(char *s, int depth)
{
    if (depth < 0) return 0;
    if (!*s) return depth == 0;
    if (*s == '(') depth++;
    if (*s == ')') depth--;
    return brackets(s + 1, depth);
}
U paths(int n, int m)
{
    static U p[68][68];
    if (!n || !m) return 1;
    if (!p[n][m]) p[n][m] = paths(n - 1, m) + paths(n, m - 1);
    return p[n][m];
}
int main(void)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    int k, n, m;
    char s[401];
    while (1)
    {
        puts("1. Степень двойки  2. Цифры и палиндром  3. Перевод из десятичной системы");
        puts("4. Суммы  5. Сочетания  6. Лестница  7. Скобки  8. Решётка  0. Выход");
        if (scanf("%d", &k) != 1 || !k) break;
        if (k == 7)
        {
            puts("Строка до 100 символов");
            if (scanf(" %400[^\n]", s) != 1) break;
            puts(brackets(s, 0) ? "YES" : "NO");
            continue;
        }
        puts("Введите n");
        if (scanf("%d", &n) != 1) break;
        if (n < 0)
        {
            puts("Нужно неотрицательное число");
            continue;
        }
        switch (k)
        {
        case 1:
            if (n <= 30)
                printf("2^%d = %d\n", n, power_of_two(n));
            else
                puts("Переполнение int");
            break;
        case 2: {
            U r = reverse(n, 0);
            printf("Произведение %llu\nСумма %d\nРеверс %llu\n", product(n), sum(n), r);
            puts(r == (U)n ? "Палиндром" : "Не палиндром");
            break;
        }
        case 3:
            puts("Основание от 2 до 16");
            if (scanf("%d", &m) != 1) return 1;
            if (m >= 2 && m <= 16)
            {
                convert(n, m);
                puts("");
            }
            else
                puts("Неверное основание");
            break;
        case 4:
            if (n > 2000)
            {
                puts("Допустимо до 2000");
                break;
            }
            printf("Сумма пар %lld\nРяд 1 + 1/2 + ... + 1/n = %.8f\n", pairs(n), series(n));
            printf("Сумма квадратов %lld\nСумма от 1 до n %d\n", squares(n), progression(n));
            break;
        case 5:
            puts("Введите k");
            if (scanf("%d", &m) != 1) return 1;
            if (n <= 67 && m >= 0 && m <= n)
                printf("C = %llu\n", choose(n, m));
            else
                puts("Нужно 0 <= k <= n <= 67");
            break;
        case 6:
            if (n <= 15)
                printf("Способов %d\n", ways(n));
            else
                puts("Допустимо до 15 ступеней");
            break;
        case 8:
            puts("Введите m");
            if (scanf("%d", &m) != 1) return 1;
            if (n > 0 && n <= 66 && m > 0 && m <= 67 - n)
                printf("Путей %llu\n", paths(n, m));
            else
                puts("Нужны положительные размеры, n + m <= 67");
            break;
        }
    }
    return 0;
}
