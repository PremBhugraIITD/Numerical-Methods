#include <iostream>
#include <math.h>
#include <fstream>
using namespace std;
double function(double y)
{
    return (-1 * (y * y));
}
double func1(double x, double h, double x_prev)
{
    return ((h * x * x) + x - x_prev);
}
double derivative1(double x, double h)
{
    double ans = (2 * h * x) + 1;
    return ans;
}
double func2(double x, double h, double x_prev)
{
    return ((0.5 * h * x * x) + x + (0.5 * h * x_prev * x_prev) - x_prev);
}
double derivative2(double x, double h)
{
    double ans = (h * x) + 1;
    return ans;
}
double newton_rhapson1(double X, double h, double x_prev)
{
    double error;
    double Xnew = X;
    while (true)
    {
        double X_old = Xnew;
        Xnew = X_old - (func1(X_old, h, x_prev) / derivative1(X_old, h));
        error = abs(Xnew - X_old);
        if (error < 1e-4)
        {
            break;
        }
    }
    return Xnew;
}
double newton_rhapson2(double X, double h, double x_prev)
{
    double error;
    double Xnew = X;
    while (true)
    {
        double X_old = Xnew;
        Xnew = X_old - (func2(X_old, h, x_prev) / derivative2(X_old, h));
        error = abs(Xnew - X_old);
        if (error < 1e-4)
        {
            break;
        }
    }
    return Xnew;
}
void Euler_explicit(double h, double *ans, int n)
{
    for (int i = 1; i < n; i++)
    {
        ans[i] = ans[i - 1] + h * function(ans[i - 1]);
    }
}
void Crank_nicholson(double h, double *ans, int n)
{
    for (int i = 1; i < n; i++)
    {
        ans[i] = newton_rhapson2(1, h, ans[i - 1]);
    }
}
void Euler_implicit(double h, double *ans, int n)
{
    for (int i = 1; i < n; i++)
    {
        ans[i] = newton_rhapson1(1, h, ans[i - 1]);
    }
}
int main()
{
    ofstream f;
    f.open("Output.txt");
    f << "For step sizes of 0.1:" << endl;
    f << "Through Euler Explicit Method:" << endl;
    int size1 = ((2 - 0) / 0.1) + 1;
    double *output1 = new double[size1];
    output1[0] = 1;
    Euler_explicit(0.1, output1, size1);
    for (int i = 0; i < size1; i++)
    {
        f << output1[i] << endl;
    }
    f << "Through Crank Nicholson Method:" << endl;
    int size2 = ((2 - 0) / 0.1) + 1;
    double *output2 = new double[size2];
    output2[0] = 1;
    Crank_nicholson(0.1, output2, size2);
    for (int i = 0; i < size2; i++)
    {
        f << output2[i] << endl;
    }
    f << "Through Euler Implicit Method:" << endl;
    int size3 = ((2 - 0) / 0.1) + 1;
    double *output3 = new double[size3];
    output3[0] = 1;
    Euler_implicit(0.1, output3, size3);
    for (int i = 0; i < size3; i++)
    {
        f << output3[i] << endl;
    }
    f << "For step sizes of 0.2:" << endl;
    f << "Through Euler Explicit Method:" << endl;
    int size4 = ((2 - 0) / 0.2) + 1;
    double *output4 = new double[size4];
    output4[0] = 1;
    Euler_explicit(0.2, output4, size4);
    for (int i = 0; i < size4; i++)
    {
        f << output4[i] << endl;
    }
    f << "Through Crank Nicholson Method:" << endl;
    int size5 = ((2 - 0) / 0.2) + 1;
    double *output5 = new double[size5];
    output5[0] = 1;
    Crank_nicholson(0.2, output5, size5);
    for (int i = 0; i < size5; i++)
    {
        f << output5[i] << endl;
    }
    f << "Through Euler Implicit Method:" << endl;
    int size6 = ((2 - 0) / 0.2) + 1;
    double *output6 = new double[size6];
    output6[0] = 1;
    Euler_implicit(0.2, output6, size6);
    for (int i = 0; i < size6; i++)
    {
        f << output6[i] << endl;
    }
    f << "For step sizes of 0.5:" << endl;
    f << "Through Euler Explicit Method:" << endl;
    int size7 = ((2 - 0) / 0.5) + 1;
    double *output7 = new double[size7];
    output7[0] = 1;
    Euler_explicit(0.5, output7, size7);
    for (int i = 0; i < size7; i++)
    {
        f << output7[i] << endl;
    }
    f << "Through Crank Nicholson Method:" << endl;
    int size8 = ((2 - 0) / 0.5) + 1;
    double *output8 = new double[size8];
    output8[0] = 1;
    Crank_nicholson(0.5, output8, size8);
    for (int i = 0; i < size8; i++)
    {
        f << output8[i] << endl;
    }
    f << "Through Euler Implicit Method:" << endl;
    int size9 = ((2 - 0) / 0.5) + 1;
    double *output9 = new double[size9];
    output9[0] = 1;
    Euler_implicit(0.5, output9, size9);
    for (int i = 0; i < size9; i++)
    {
        f << output9[i] << endl;
    }
    f << "For step sizes of 1:" << endl;
    f << "Through Euler Explicit Method:" << endl;
    int size10 = ((2 - 0) / 1) + 1;
    double *output10 = new double[size10];
    output10[0] = 1;
    Euler_explicit(1, output10, size10);
    for (int i = 0; i < size10; i++)
    {
        f << output10[i] << endl;
    }
    f << "Through Crank Nicholson Method:" << endl;
    int size11 = ((2 - 0) / 1) + 1;
    double *output11 = new double[size11];
    output11[0] = 1;
    Crank_nicholson(1, output11, size11);
    for (int i = 0; i < size11; i++)
    {
        f << output11[i] << endl;
    }
    f << "Through Euler Implicit Method:" << endl;
    int size12 = ((2 - 0) / 1) + 1;
    double *output12 = new double[size12];
    output12[0] = 1;
    Euler_implicit(1, output12, size12);
    for (int i = 0; i < size12; i++)
    {
        f << output12[i] << endl;
    }
    f << "For step sizes of 2:" << endl;
    f << "Through Euler Explicit Method:" << endl;
    int size13 = ((2 - 0) / 2) + 1;
    double *output13 = new double[size13];
    output13[0] = 1;
    Euler_explicit(2, output13, size13);
    for (int i = 0; i < size13; i++)
    {
        f << output13[i] << endl;
    }
    f << "Through Crank Nicholson Method:" << endl;
    int size14 = ((2 - 0) / 2) + 1;
    double *output14 = new double[size14];
    output14[0] = 1;
    Crank_nicholson(2, output14, size14);
    for (int i = 0; i < size14; i++)
    {
        f << output14[i] << endl;
    }
    f << "Through Euler Implicit Method:" << endl;
    int size15 = ((2 - 0) / 2) + 1;
    double *output15 = new double[size15];
    output15[0] = 1;
    Euler_implicit(2, output15, size15);
    for (int i = 0; i < size15; i++)
    {
        f << output15[i] << endl;
    }
    delete[] output1;
    delete[] output2;
    delete[] output3;
    delete[] output4;
    delete[] output5;
    delete[] output6;
    delete[] output7;
    delete[] output8;
    delete[] output9;
    delete[] output10;
    delete[] output11;
    delete[] output12;
    delete[] output13;
    delete[] output14;
    delete[] output15;
    f.close();
}