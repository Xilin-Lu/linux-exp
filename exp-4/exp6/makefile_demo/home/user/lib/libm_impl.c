/* home/user/lib/libm_impl.c — 自定义动态库 libm.so 的实现 */
double my_square(double x)
{
    return x * x;
}

double my_hypotenuse_sq(double a, double b)
{
    return a * a + b * b;
}
