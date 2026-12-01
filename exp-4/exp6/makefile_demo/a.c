#include <stdio.h>

int compute_b(int x, int y);
double compute_c(double x, double y);
int compute_d(int x);

int main(void)
{
    int rb = compute_b(3, 4);
    double rc = compute_c(3.0, 4.0);
    int rd = compute_d(5);

    printf("compute_b(3, 4) [via assmb.s & defs.h]       = %d\n", rb);
    printf("compute_c(3.0, 4.0) [via home/user/lib/libm.so] = %.2f\n", rc);
    printf("compute_d(5) [via defs.h]                    = %d\n", rd);
    return 0;
}
