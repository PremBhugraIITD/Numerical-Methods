#include <iostream>
#include <math.h>
#include<fstream>
using namespace std;
pair<double, double> root(double r, double s)
{
    double temp = (r * r) + (4 * s);
    double root1 = (r + sqrt(temp)) / 2;
    root1 = (root1 < 0 || temp < 0) ? 0 : root1;
    double root2 = (r - sqrt(temp)) / 2;
    root2 = (root2 < 0 || temp < 0) ? 0 : root2;
    pair<double, double> ans;
    ans.first = root1;
    ans.second = root2;
    return ans;
}
pair<double, double> Bairstow(int n, double &r, double &s, double *A, double *B)
{
    B[n] = A[n];
    B[n - 1] = A[n - 1] + (r * B[n]);
    for (int i = n - 2; i >= 0; i--)
    {
        B[i] = A[i] + (r * B[i + 1]) + (s * B[i + 2]);
    }
    double *C = new double[n];
    C[n - 1] = B[n];
    C[n - 2] = B[n - 1] + (r * C[n - 1]);
    for (int i = n - 3; i >= 0; i--)
    {
        C[i] = B[i + 1] + (r * C[i + 1]) + (s * C[i + 2]);
    }
    double delta_s = ((-1 * B[0]) + ((C[0] / C[1]) * B[1])) / (C[1] - ((C[0] / C[1]) * C[2]));
    double delta_r = ((-1 * B[1]) - (C[2] * delta_s)) / C[1];
    r = r + delta_r;
    s = s + delta_s;
    pair<double, double> percentage_errors;
    percentage_errors.first = abs((delta_r / r) * 100);
    percentage_errors.second = abs((delta_s / s) * 100);
    return percentage_errors;
}
int main()
{
    ifstream f;
    ofstream t;
    f.open("Input.txt");
    t.open("Output.txt");
    int p = 2;
    while (p--)
    {
        // Enter the degree of the polynomial:
        int degree;
        f >> degree;
        double temp = degree;
        // Enter the value of initial guesses for r and s:
        double r, s;
        f >> r >> s;
        // Enter the coefficient for each term in the polynomial (starting from the term with the degree 0):
        double *coefficients = new double[degree + 1];
        for (int i = 0; i < degree + 1; i++)
        {
            f >> coefficients[i];
        }
        double *B = new double[degree + 1];
        for (int i = 0; i < degree + 1; i++)
        {
            B[i] = 0;
        }
        double *roots = new double[degree];
        int k = 0;
        pair<double, double> errors;
        while (degree > 2)
        {
            errors = Bairstow(degree, r, s, coefficients, B);
            while (errors.first > 1e-5 || errors.second > 1e-5)
            {
                errors = Bairstow(degree, r, s, coefficients, B);
            }
            pair<double, double> ans = root(r, s);
            roots[k++] = ans.first;
            roots[k++] = ans.second;
            degree = degree - 2;
            int x = 0;
            while (x < degree + 1)
            {
                coefficients[x] = B[x + 2];
                x++;
            }
            while (x < degree + 3)
            {
                coefficients[x] = 0;
                x++;
            }
        }
        if (degree == 2)
        {
            roots[k++] = ((-1 * coefficients[1]) + sqrt((coefficients[1] * coefficients[1]) - (4 * coefficients[0] * coefficients[2]))) / (2 * coefficients[2]);
            roots[k - 1] = (roots[k - 1] > 0) ? roots[k - 1] : 0;
            roots[k++] = ((-1 * coefficients[1]) - sqrt((coefficients[1] * coefficients[1]) - (4 * coefficients[0] * coefficients[2]))) / (2 * coefficients[2]);
            roots[k - 1] = (roots[k - 1] > 0) ? roots[k - 1] : 0;
        }
        else if (degree == 1)
        {
            roots[k++] = (-1 * coefficients[0]) / coefficients[1];
            roots[k - 1] = (roots[k - 1] > 0) ? roots[k - 1] : 0;
        }
        t<<"The positive real roots for the polynomial are:" << endl;
        for (int i = 0; i < temp; i++)
        {
            if (roots[i] != 0)
            {
                t << roots[i] << endl;
            }
        }
        delete[] roots;
        delete[] B;
        delete[] coefficients;
    }
    f.close();
    t.close();
}