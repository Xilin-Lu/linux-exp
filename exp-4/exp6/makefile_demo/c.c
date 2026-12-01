extern double my_square(double x);
extern double my_hypotenuse_sq(double a, double b);

double compute_c(double x, double y)
{
    return my_hypotenuse_sq(x, y) + my_square(2.0);
}
