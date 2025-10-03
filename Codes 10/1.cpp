#include <iostream>
#include <math.h>
#include <iomanip>
#include <fstream>
using namespace std;
double function(double t)
{
    return sin(t) * sin(t);
}
double slope(double *arr, int size)
{
    if (size == 1)
    {
        return function(arr[0]);
    }
    else
    {
        return (slope(arr, size - 1) - slope(arr + 1, size - 1)) / (arr[0] - arr[size - 1]);
    }
}
int main()
{
    ifstream f;
    ofstream s;
    f.open("Input.txt");
    s.open("Output.txt");
    s << setprecision(10);
    // Enter the degree of the polynomial you want to generate
    int n;
    f >> n;
    // Enter the " << n + 1 << " points
    double *points = new double[n + 1];
    for (int i = 0; i < n + 1; i++)
    {
        f >> points[i];
    }
    double *ans = new double[n + 1];
    for (int i = 0; i < n + 1; i++)
    {
        double *arr = new double[i + 1];
        for (int j = i; j >= 0; j--)
        {
            arr[j] = points[i - j];
        }
        ans[i] = slope(arr, i + 1);
        delete[] arr;
    }
    s << "The coefficients are:" << endl;
    for (int i = 0; i < n + 1; i++)
    {
        s << ans[i] << " ";
    }
    s << endl;
    s << "The Newton polynomial is:" << endl;
    for (int i = 0; i < n + 1; i++)
    {
        if (ans[0] < 0)
        {
            s << "-";
        }
        s << abs(ans[i]);
        for (int j = 0; j < i; j++)
        {
            s << "(x - " << points[j] << ")";
        }
        if (i != n)
        {
            if (ans[i + 1] >= 0)
            {
                s << " + ";
            }
            else
            {
                s << " - ";
            }
        }
    }
    s << endl;
    s << "The Lagrangian polynomial is:" << endl;
    if (function(points[0]) < 0)
    {
        s << "-";
    }
    for (int i = 0; i < n + 1; i++)
    {
        s << abs(function(points[i]));
        for (int j = 0; j < n + 1; j++)
        {
            if (j == i)
            {
                continue;
            }
            s << "(x - " << points[j] << ")";
        }
        s << "/";
        double product = 1;
        for (int j = 0; j < n + 1; j++)
        {
            if (j == i)
            {
                continue;
            }
            product *= points[i] - points[j];
        }
        s << abs(product);
        product = 1;
        for (int j = 0; j < n + 1; j++)
        {
            if (j == i + 1)
            {
                continue;
            }
            product *= points[i + 1] - points[j];
        }
        if (i != n)
        {
            if (function(points[i + 1]) * product >= 0)
            {
                s << " + ";
            }
            else
            {
                s << " - ";
            }
        }
    }
    s << endl;
    f.close();
    s.close();
    delete[] points;
    delete[] ans;
}