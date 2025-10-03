#include <iostream>
#include <math.h>
#include <limits.h>
#include <fstream>
using namespace std;
double function(double x)
{
    double ans = (x - ((exp(x)) / 3));
    return ans;
}
double bisection(double Xl, double Xr, int &n1)
{
    double product = function(Xl) * function(Xr);
    if (product > 0)
    {
        cout << "Wrong values for Xl and Xr" << endl;
        return -1;
    }
    double error;
    double Xavg = INT_MAX;
    double fl = function(Xl);
    while (true)
    {
        n1++;
        double X_old = Xavg;
        Xavg = (Xl + Xr) / 2;
        double fr = function(Xavg);
        error = abs(Xavg - X_old);
        product = fl * fr;
        if (product < 0)
        {
            Xr = Xavg;
        }
        else if (product > 0)
        {
            Xl = Xavg;
            fl = fr;
        }
        else
        {
            error = 0;
        }
        if (error < 1e-4)
        {
            break;
        }
    }
    return Xavg;
}
double regula_falsi(double Xl, double Xr, int &n2)
{
    double product = function(Xl) * function(Xr);
    if (product > 0)
    {
        cout << "Wrong values for Xl and Xr" << endl;
        return -1;
    }
    double error;
    double fl = function(Xl);
    double fr = function(Xr);
    double Xnew = INT_MAX;
    int il = 0, ir = 0;
    while (true)
    {
        n2++;
        double X_old = Xnew;
        Xnew = Xl - (fl * ((Xr - Xl) / (fr - fl)));
        double fnew = function(Xnew);
        error = abs(Xnew - X_old);
        product = fl * fnew;
        if (product < 0)
        {
            Xr = Xnew;
            fr = fnew;
            ir = 0;
            il++;
            if (il >= 2)
            {
                fl = fl / 2;
            }
        }
        else if (product > 0)
        {
            Xl = Xnew;
            fl = fnew;
            il = 0;
            ir++;
            if (ir >= 2)
            {
                fr = fr / 2;
            }
        }
        else
        {
            error = 0;
        }
        if (error < 1e-4)
        {
            break;
        }
    }
    return Xnew;
}
double g1(double x)
{
    double ans = exp(x) / 3;
    return ans;
}
double g2(double x)
{
    double ans = log(3 * x);
    return ans;
}
pair<double, double> fixed_point_iteration(double X, int &n3, int &n4)
{
    pair<double, double> ans;
    double error;
    double Xnew = X;
    while (true)
    {
        n3++;
        double X_old = Xnew;
        Xnew = g1(X_old);
        error = abs(Xnew - X_old);
        if (error < 1e-4)
        {
            break;
        }
    }
    ans.first = Xnew;
    Xnew = X;
    while (true)
    {
        n4++;
        double X_old = Xnew;
        Xnew = g2(X_old);
        error = abs(Xnew - X_old);
        if (error < 1e-4)
        {
            break;
        }
    }
    ans.second = Xnew;
    return ans;
}
double derivative(double x)
{
    double ans = 1 - (exp(x) / 3);
    return ans;
}
double newton_rhapson(double X, int &n5)
{
    double error;
    double Xnew = X;
    while (true)
    {
        double X_old = Xnew;
        Xnew = X_old - (function(X_old) / derivative(X_old));
        error = abs(Xnew - X_old);
        if (error < 1e-4)
        {
            break;
        }
        n5++;
    }
    return Xnew;
}
double secant(double X0, double X1, int &n6)
{
    double error;
    double Xnew = INT_MAX;
    while (true)
    {
        n6++;
        double X_old = X0;
        Xnew = X1 - ((function(X1) * (X0 - X1)) / (function(X0) - function(X1)));
        error = abs(Xnew - X_old);
        if (error < 1e-4)
        {
            break;
        }
        X0 = X1;
        X1 = Xnew;
    }
    return Xnew;
}
int main()
{
    ifstream f;
    ofstream s;
    f.open("Input.txt");
    s.open("Output.txt");
    // Enter the values for initial guesses for Bisection method
    double Xl1, Xr1;
    f >> Xl1 >> Xr1;
    int i = 0, j = 0, k = 0, l = 0, m = 0, n = 0, o = 0, p = 0, q = 0, r = 0;
    s << "The root through Bisection method is " << bisection(Xl1, Xr1, i) << endl;
    s << "Number of iterations taken = " << i << endl;
    // Enter the values for initial guesses for Bisection method
    double Xl2, Xr2;
    f >> Xl2 >> Xr2;
    s << "The root through Bisection method is " << bisection(Xl2, Xr2, j) << endl;
    s << "Number of iterations taken = " << j << endl;
    // Enter the values for intial guesses for Regula Falsi method
    double Xl3, Xr3;
    f >> Xl3 >> Xr3;
    s << "The root through Regula Falsi  method is " << regula_falsi(Xl3, Xr3, k) << endl;
    s << "Number of iterations taken = " << k << endl;
    // Enter the values for intial guesses for Regula Falsi method
    double Xl4, Xr4;
    f >> Xl4 >> Xr4;
    s << "The root through Regula Falsi method is " << regula_falsi(Xl4, Xr4, l) << endl;
    s << "Number of iterations taken = " << l << endl;
    // Enter the value for initial guess for Fixed Point Iteration method
    double X1;
    f >> X1;
    pair<double, double> ans = fixed_point_iteration(X1, m, n);
    s << "The roots through Fixed Point iteration are : " << ans.first << "   " << ans.second << endl;
    s << "Number of iterations taken = " << m << " and " << n << ", respecitvely." << endl;
    // Enter the values for intial guesses for Newton Rhapson method
    double X2;
    f >> X2;
    s << "The root through Newton Rhapson method is " << newton_rhapson(X2, o) << endl;
    s << "Number of iterations taken = " << o << endl;
    // Enter the values for intial guesses for Newton Rhapson method
    double X3;
    f >> X3;
    s << "The root through Newton Rhapson method is " << newton_rhapson(X3, p) << endl;
    s << "Number of iterations taken = " << p << endl;
    // Enter the values for intial guesses for Secant method
    double X4, X5;
    f >> X4 >> X5;
    s << "The root through Secant method is " << secant(X4, X5, q) << endl;
    s << "Number of iterations taken = " << q << endl;
    // Enter the values for intial guesses for Secant method
    double X6, X7;
    f >> X6 >> X7;
    s << "The root through Secant method is " << secant(X6, X7, r) << endl;
    s << "Number of iterations taken = " << r << endl;
    f.close();
    s.close();
}