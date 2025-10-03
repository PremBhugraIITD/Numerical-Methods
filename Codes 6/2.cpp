#include <iostream>
#include <math.h>
#include <fstream>
using namespace std;
double RMSE(double *errors, int n)
{
    double sum = 0;
    for (int i = 0; i < n; i++)
    {
        sum += errors[i] * errors[i];
    }
    return pow(sum / n, 0.5);
}
double func1(double x1, double x2, double x3)
{
    return (pow(x1, 2) + pow(x2, 2) + pow(x3, 2) - 4);
}
double func2(double x1, double x2, double x3)
{
    return (pow(x1, 2) + pow(x2, 2) - 1);
}
double func3(double x1, double x2, double x3)
{
    return (4 * pow(x2, 2) + pow(x3, 2) - 4);
}
void derivative1(double *arr, double *ans)
{
    double h = 0.00001;
    for (int i = 0; i < 3; i++)
    {
        double temp = arr[i];
        arr[i] = arr[i] + h;
        double m = func1(arr[0], arr[1], arr[2]);
        arr[i] = arr[i] - h - h;
        double n = func1(arr[0], arr[1], arr[2]);
        arr[i] = temp;
        ans[i] = (m - n) / (2 * h);
    }
}
void derivative2(double *arr, double *ans)
{
    double h = 0.00001;
    for (int i = 0; i < 3; i++)
    {
        double temp = arr[i];
        arr[i] = arr[i] + h;
        double m = func2(arr[0], arr[1], arr[2]);
        arr[i] = arr[i] - h - h;
        double n = func2(arr[0], arr[1], arr[2]);
        arr[i] = temp;
        ans[i] = (m - n) / (2 * h);
    }
}
void derivative3(double *arr, double *ans)
{
    double h = 0.00001;
    for (int i = 0; i < 3; i++)
    {
        double temp = arr[i];
        arr[i] = arr[i] + h;
        double m = func3(arr[0], arr[1], arr[2]);
        arr[i] = arr[i] - h - h;
        double n = func3(arr[0], arr[1], arr[2]);
        arr[i] = temp;
        ans[i] = (m - n) / (2 * h);
    }
}
void gauss_elimination(double **A, double *B, double *X)
{
    double **AB = new double *[3];
    for (int i = 0; i < 3; i++)
    {
        AB[i] = new double[4];
    }
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            AB[i][j] = A[i][j];
        }
    }
    for (int i = 0; i < 3; i++)
    {
        AB[i][3] = B[i];
    }
    for (int k = 0; k < 2; k++)
    {
        int p = k;
        double big = AB[k][k];
        for (int i = k + 1; i < 3; i++)
        {
            if (AB[i][k] > big)
            {
                big = AB[i][k];
                p = i;
            }
        }
        if (p != k)
        {
            for (int i = k; i < 4; i++)
            {
                swap(AB[k][i], AB[p][i]);
            }
        }
        for (int i = k + 1; i < 3; i++)
        {
            double temp = AB[i][k] / AB[k][k];
            for (int j = k; j < 4; j++)
            {
                AB[i][j] = AB[i][j] - (AB[k][j] * temp);
            }
        }
    }
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            A[i][j] = AB[i][j];
        }
    }
    for (int i = 0; i < 3; i++)
    {
        B[i] = AB[i][3];
    }
    X[2] = B[2] / A[2][2];
    for (int i = 1; i >= 0; i--)
    {
        int j = 2;
        double sub = 0;
        while (j > i)
        {
            sub += A[i][j] * X[j];
            j--;
        }
        X[i] = (B[i] - sub) / A[i][i];
    }
    for (int i = 0; i < 3; i++)
    {
        delete[] AB[i];
    }
    delete[] AB;
}
void newton_rhapson(double *guesses)
{
    double **J = new double *[3];
    for (int i = 0; i < 3; i++)
    {
        J[i] = new double[3];
    }
    double *d1 = new double[3];
    derivative1(guesses, d1);
    double *d2 = new double[3];
    derivative2(guesses, d2);
    double *d3 = new double[3];
    derivative3(guesses, d3);
    for (int i = 0; i < 3; i++)
    {
        J[0][i] = d1[i];
    }
    for (int i = 0; i < 3; i++)
    {
        J[1][i] = d2[i];
    }
    for (int i = 0; i < 3; i++)
    {
        J[2][i] = d3[i];
    }
    double *f = new double[3];
    double *delta_x = new double[3];
    f[0] = -1 * func1(guesses[0], guesses[1], guesses[2]);
    f[1] = -1 * func2(guesses[0], guesses[1], guesses[2]);
    f[2] = -1 * func3(guesses[0], guesses[1], guesses[2]);
    gauss_elimination(J, f, delta_x);
    double *ans = new double[3];
    for (int i = 0; i < 3; i++)
    {
        ans[i] = guesses[i] + delta_x[i];
    }
    for (int i = 0; i < 3; i++)
    {
        guesses[i] = ans[i];
    }
    for (int i = 0; i < 3; i++)
    {
        delete[] J[i];
    }
    delete[] J;
    delete[] f;
    delete[] delta_x;
    delete[] ans;
    delete[] d1;
    delete[] d2;
    delete[] d3;
}
int main()
{
    ifstream f;
    ofstream s;
    f.open("Input.txt");
    s.open("Output.txt");
    double *X_old = new double[3];
    double *X_new = new double[3];
    double *errors = new double[3];
    // Enter the value of initial guesses for x, y and z
    for (int i = 0; i < 3; i++)
    {
        int x;
        f >> x;
        X_new[i] = x;
    }
    int n = 0;
    do
    {
        n++;
        for (int i = 0; i < 3; i++)
        {
            X_old[i] = X_new[i];
        }
        newton_rhapson(X_new);
        for (int i = 0; i < 3; i++)
        {
            errors[i] = abs(X_new[i] - X_old[i]);
        }
    } while (RMSE(errors, 3) > 1e-5);
    s << "The solutions are:" << endl;
    for (int i = 0; i < 3; i++)
    {
        s << X_new[i] << endl;
    }
    s << "Number of iterations taken = " << n << endl;
    delete[] X_old;
    delete[] X_new;
    delete[] errors;
    f.close();
    s.close();
}