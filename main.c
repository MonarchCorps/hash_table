#include <stdio.h>

int add (int *x)
{
    return *x += 2;
}

int main(void)
{
    int x = 3;
    add(&x);

    printf("%d", x);
    return 0;
}
