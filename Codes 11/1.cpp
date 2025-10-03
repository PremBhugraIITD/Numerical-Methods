#include <iostream>
#include <math.h>
#include<fstream>
using namespace std;
double slope(double x)
{
    return (((2.5 * (1e+3) / (1e-2)) / (120 * 200 * (1e+9) * 0.0003 * 3)) * (-5 * pow(x, 4) + 6 * 9 * pow(x, 2) - 81));
}
double two_point_forward(double x, double delta_x)
{
    return ((slope(x + delta_x) - slope(x)) / delta_x);
}
double two_point_backward(double x, double delta_x)
{
    return ((slope(x) - slope(x - delta_x)) / delta_x);
}
double two_point_central(double x, double delta_x)
{
    return ((slope(x + delta_x) - slope(x - delta_x)) / (2 * delta_x));
}
double three_point_forward(double x, double delta_x)
{
    return ((slope(x + 2 * delta_x) - 2 * slope(x + delta_x) + slope(x)) / pow(delta_x, 2));
}
double three_point_backward(double x, double delta_x)
{
    return ((slope(x) - 2 * slope(x - delta_x) + slope(x - 2 * delta_x)) / pow(delta_x, 2));
}
double three_point_central(double x, double delta_x)
{
    return ((slope(x + delta_x) - 2 * slope(x) + slope(x - delta_x)) / pow(delta_x, 2));
}
double trapezoidal(double a, double b, double delta_x)
{
    if (a == b)
    {
        return 0;
    }
    double sum = 0;
    sum += slope(a);
    a += delta_x;
    while (a != b)
    {
        sum += 2 * slope(a);

        a += delta_x;
    }
    sum += slope(a);
    return ((delta_x * sum) / 2);
}
double simpson_one_third(double a, double b, double delta_x)
{
    if (a == b)
    {
        return 0;
    }
    double sum = 0;
    sum += slope(a);

    a += delta_x;
    double temp = a;
    while (a != b - delta_x)
    {
        sum += 4 * slope(a);

        a += 2 * delta_x;
    }
    sum += 4 * slope(a);

    a = temp;
    a += delta_x;
    while (a != b)
    {
        sum += 2 * slope(a);

        a += 2 * delta_x;
    }
    sum += slope(a);

    return ((delta_x * sum) / 3);
}
double simpson_three_eighth(double a, double b, double delta_x)
{
    if (a == b)
    {
        return 0;
    }
    double sum = 0;
    sum += slope(a);

    a += delta_x;
    double temp = a;
    while (a != b - 2 * delta_x)
    {
        sum += 3 * slope(a);

        a += 3 * delta_x;
    }
    sum += 3 * slope(a);

    a = temp;
    a += delta_x;
    while (a != b - delta_x)
    {
        sum += 3 * slope(a);

        a += 3 * delta_x;
    }
    sum += 3 * slope(a);

    a = temp;
    a += 2 * delta_x;
    while (a != b)
    {
        sum += 2 * slope(a);

        a += 3 * delta_x;
    }
    sum += slope(a);

    return ((3 * delta_x * sum) / 8);
}
double gauss_legendre_quadrature(double a, double b)
{
    double a0 = (a + b) / 2;
    double a1 = (b - a) / 2;
    return (a1 * (slope(a0 + (a1 * (1 / sqrt(3)))) + slope(a0 + (a1 * (-1 / sqrt(3))))));
}
int main()
{
    ofstream f;
    ifstream s;
    f.open("Output.txt");
    s.open("Input.txt");
    double a,b,delta_x;
    //Enter the value of integration limits and segment length
    s>>a>>b>>delta_x;
    f << "Deflection of beam from x = 0 :" << endl;
    f << "Through Trapezoidal Rule:" << endl;
    while (a != b + 0.125)
    {
        f << "x = " << a << "      :       " << trapezoidal(0, a, 0.125) << endl;
        a += 0.125;
    }
    f << "Through Simpson's 1/3rd Rule:" << endl;
    a = 0;
    while (a != b + 2 * 0.125)
    {
        f << "x = " << a << "      :       " << simpson_one_third(0, a, 0.125) << endl;
        a += 2 * 0.125;
    }
    f << "Through Simpson's 3/8th Rule:" << endl;
    a = 0;
    while (a != b + 3 * 0.125)
    {
        f << "x = " << a << "      :       " << simpson_three_eighth(0, a, 0.125) << endl;
        a += 3 * 0.125;
    }
    f << "Through Gauss Legendre Quadrature Rule:" << endl;
    a = 0;
    while (a != b + 0.125)
    {
        f << "x = " << a << "      :       " << gauss_legendre_quadrature(0, a) << endl;
        a += 0.125;
    }
    f << "Moment of beam :" << endl;
    a = 0;
    f << "Through Two Point Forward Difference Method:" << endl;
    f << "x = " << a << "      :       "
         << "Not Defined" << endl;
    a += 0.125;
    while (a != b)
    {
        f << "x = " << a << "      :       " << 200 * (1e+9) * 0.0003 * two_point_forward(a, 0.125) << endl;
        a += 0.125;
    }
    f << "x = " << a << "      :       "
         << "Not Defined" << endl;
    a = 0;
    f << "Through Two Point Backward Difference Method:" << endl;
    f << "x = " << a << "      :       "
         << "Not Defined" << endl;
    a += 0.125;
    while (a != b)
    {
        f << "x = " << a << "      :       " << 200 * (1e+9) * 0.0003 * two_point_backward(a, 0.125) << endl;
        a += 0.125;
    }
    f << "x = " << a << "      :       "
         << "Not Defined" << endl;
    a = 0;
    f << "Through Two Point Central Difference Method:" << endl;
    f << "x = " << a << "      :       "
         << "Not Defined" << endl;
    a += 0.125;
    while (a != b)
    {
        f << "x = " << a << "      :       " << 200 * (1e+9) * 0.0003 * two_point_central(a, 0.125) << endl;
        a += 0.125;
    }
    f << "x = " << a << "      :       "
         << "Not Defined" << endl;
    f << "Shear of beam :" << endl;
    a = 0;
    f << "Through Three Point Forward Difference Method:" << endl;
    f << "x = " << a << "      :       "
         << "Not Defined" << endl;
    a += 0.125;
    while (a != b)
    {
        f << "x = " << a << "      :       " << 200 * (1e+9) * 0.0003 * three_point_forward(a, 0.125) << endl;
        a += 0.125;
    }
    f << "x = " << a << "      :       "
         << "Not Defined" << endl;
    a = 0;
    f << "Through Three Point Backward Difference Method:" << endl;
    f << "x = " << a << "      :       "
         << "Not Defined" << endl;
    a += 0.125;
    while (a != b)
    {
        f << "x = " << a << "      :       " << 200 * (1e+9) * 0.0003 * three_point_backward(a, 0.125) << endl;
        a += 0.125;
    }
    f << "x = " << a << "      :       "
         << "Not Defined" << endl;
    a = 0;
    f << "Through Three Point Central Difference Method:" << endl;
    f << "x = " << a << "      :       "
         << "Not Defined" << endl;
    a += 0.125;
    while (a != b)
    {
        f << "x = " << a << "      :       " << 200 * (1e+9) * 0.0003 * three_point_central(a, 0.125) << endl;
        a += 0.125;
    }
    f << "x = " << a << "      :       "
         << "Not Defined" << endl;
    f.close();
    s.close();
}