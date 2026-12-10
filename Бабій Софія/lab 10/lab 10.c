#include <stdio.h>

int strLength(const char *s)
{
    int n = 0;
    while (s[n] != '\0')
        n++;
    return n;
}

int main(void)
{
    char str[256];

    printf("Введіть рядок: ");
    if (fgets(str, sizeof(str), stdin) == NULL)
        return 1;

    int len = strLength(str);
    if (len > 0 && str[len - 1] == '\n')
        str[len - 1] = '\0';

    printf("Довжина: %d\n", strLength(str));
    return 0;
}




#include <stdio.h>
#include <stdlib.h>

int* toPoint(int x, int y)
{
    int *p = (int*)malloc(2 * sizeof(int));
    if (p == NULL)
        return NULL;
    p[0] = x;
    p[1] = y;
    return p;
}

int main(void)
{
    int *pt = toPoint(7, 7);
    if (pt == NULL) {
        printf("Помилка виділення пам'яті\n");
        return 1;
    }

    printf("Точка: (%d, %d)\n", pt[0], pt[1]);
    printf("Вказівник: %p\n", (void*)pt);

    free(pt);
    pt = NULL;
    return 0;
}



#include <stdio.h>

double add(double a, double b)      { return a + b; }
double subtract(double a, double b) { return a - b; }
double multiply(double a, double b) { return a * b; }
double divide(double a, double b)   { return a / b; }

int main(void)
{
    double (*ops[4])(double, double) = { add, subtract, multiply, divide };
    const char symbols[] = "+-*/";

    char buf[128];
    printf("Введіть вираз (наприклад 1.28+3.14): ");
    if (fgets(buf, sizeof(buf), stdin) == NULL)
        return 1;

    int pos = -1, idx = -1;
    for (int i = 1; buf[i] != '\0'; i++) {
        for (int k = 0; k < 4; k++) {
            if (buf[i] == symbols[k]) {
                pos = i;
                idx = k;
                break;
            }
        }
        if (pos != -1)
            break;
    }

    if (pos == -1) {
        printf("Оператор не знайдено\n");
        return 1;
    }

    double a, b;
    if (sscanf(buf, "%lf", &a) != 1 || sscanf(buf + pos + 1, "%lf", &b) != 1) {
        printf("Некоректні операнди\n");
        return 1;
    }

    if (idx == 3 && b == 0.0) {
        printf("Ділення на нуль!\n");
        return 1;
    }

    printf("Результат: %g\n", ops[idx](a, b));
    return 0;
}
