#include <iostream>
#include <math.h>
#include <fstream>
using namespace std;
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
double Determinant(double **A, int n)
{
    if (n == 1)
    {
        return A[0][0];
    }
    else if (n == 2)
    {
        return (A[0][0] * A[1][1] - A[0][1] * A[1][0]);
    }
    double d = 0;
    for (int i = 0; i < n; i++)
    {
        double **A_sub = new double *[n - 1];
        for (int z = 0; z < n - 1; z++)
        {
            A_sub[z] = new double[n - 1];
        }
        for (int p = 1; p < n; p++)
        {
            int y = 0;
            for (int q = 0; q < n; q++)
            {
                if (q == i)
                {
                    continue;
                }
                A_sub[p - 1][y++] = A[p][q];
            }
        }
        d += pow(-1, i) * A[0][i] * Determinant(A_sub, n - 1);
        for (int x = 0; x < n - 1; x++)
        {
            delete[] A_sub[x];
        }
        delete[] A_sub;
    }
    return d;
}
void Transpose(double **A, int m, int n, double **A_trans)
{
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            A_trans[j][i] = A[i][j];
        }
    }
}
void Inverse(double **A, double **A_inv, int n)
{
    double d = Determinant(A, n);
    double **A_sub = new double *[n - 1];
    for (int i = 0; i < n - 1; i++)
    {
        A_sub[i] = new double[n - 1];
    }
    double **adjA = new double *[n];
    for (int i = 0; i < n; i++)
    {
        adjA[i] = new double[n];
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            int x = 0;
            for (int p = 0; p < n; p++)
            {
                if (p == i)
                {
                    continue;
                }
                int y = 0;
                for (int q = 0; q < n; q++)
                {
                    if (q == j)
                    {
                        continue;
                    }
                    A_sub[x][y++] = A[p][q];
                }
                x++;
            }
            adjA[i][j] = pow(-1, i + j) * Determinant(A_sub, n - 1) / d;
        }
    }
    Transpose(adjA, n, n, A_inv);
    for (int i = 0; i < n; i++)
    {
        delete[] A_sub[i];
    }
    delete[] A_sub;
}
void Multiply(double **A, double **B, int m, int n, int p, double **Product)
{
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < p; j++)
        {
            double sum = 0;
            for (int k = 0; k < n; k++)
            {
                sum += A[i][k] * B[k][j];
            }
            Product[i][j] = sum;
        }
    }
}
void Summation(double *X1, double *X2, double *Y, int n, double &a0, double &a1, double &a2)
{
    double sigma_y = 0, sigma_yx1 = 0, sigma_yx2 = 0, sigma_x1sqre = 0, sigma_x2sqre = 0, sigma_x1 = 0, sigma_x2 = 0, sigma_x1x2 = 0;
    for (int i = 0; i < n; i++)
    {
        sigma_y += Y[i];
        sigma_yx1 += Y[i] * X1[i];
        sigma_yx2 += Y[i] * X2[i];
        sigma_x1sqre += X1[i] * X1[i];
        sigma_x2sqre += X2[i] * X2[i];
        sigma_x1 += X1[i];
        sigma_x2 += X2[i];
        sigma_x1x2 += X1[i] * X2[i];
    }
    double **A = new double *[3];
    for (int i = 0; i < 3; i++)
    {
        A[i] = new double[3];
    }
    double *B = new double[3];
    double *X = new double[3];
    A[0][0] = n;
    A[1][1] = sigma_x1sqre;
    A[2][2] = sigma_x2sqre;
    A[0][1] = sigma_x1;
    A[1][0] = sigma_x1;
    A[0][2] = sigma_x2;
    A[2][0] = sigma_x2;
    A[1][2] = sigma_x1x2;
    A[2][1] = sigma_x1x2;
    B[0] = sigma_y;
    B[1] = sigma_yx1;
    B[2] = sigma_yx2;
    gauss_elimination(A, B, X);
    a0 = X[0];
    a1 = X[1];
    a2 = X[2];
    for (int i = 0; i < 3; i++)
    {
        delete[] A[i];
    }
    delete[] A;
    delete[] B;
    delete[] X;
}
void Matrix(double *X1, double *X2, double *Y, int n, double &a0, double &a1, double &a2)
{
    double **X_new = new double *[n];
    for (int i = 0; i < n; i++)
    {
        X_new[i] = new double[3];
    }
    for (int i = 0; i < n; i++)
    {
        X_new[i][0] = 1;
        X_new[i][1] = X1[i];
        X_new[i][2] = X2[i];
    }
    double **X_new_trans = new double *[3];
    for (int i = 0; i < 3; i++)
    {
        X_new_trans[i] = new double[n];
    }
    Transpose(X_new, n, 3, X_new_trans);
    double **Product1 = new double *[3];
    for (int i = 0; i < 3; i++)
    {
        Product1[i] = new double[3];
    }
    Multiply(X_new_trans, X_new, 3, n, 3, Product1);
    double **Inv = new double *[3];
    for (int i = 0; i < 3; i++)
    {
        Inv[i] = new double[3];
    }
    Inverse(Product1, Inv, 3);
    double **Product2 = new double *[3];
    for (int i = 0; i < 3; i++)
    {
        Product2[i] = new double[n];
    }
    Multiply(Inv, X_new_trans, 3, 3, n, Product2);
    double **Product3 = new double *[3];
    for (int i = 0; i < 3; i++)
    {
        Product3[i] = new double[1];
    }
    double **Y_new = new double *[n];
    for (int i = 0; i < n; i++)
    {
        Y_new[i] = new double[1];
    }
    for (int i = 0; i < n; i++)
    {
        Y_new[i][0] = Y[i];
    }
    Multiply(Product2, Y_new, 3, n, 1, Product3);
    a0 = Product3[0][0];
    a1 = Product3[1][0];
    a2 = Product3[2][0];
    for (int i = 0; i < n; i++)
    {
        delete[] X_new[i];
    }
    delete[] X_new;
    for (int i = 0; i < 3; i++)
    {
        delete[] X_new_trans[i];
    }
    delete[] X_new_trans;
    for (int i = 0; i < 3; i++)
    {
        delete[] Product1[i];
    }
    delete[] Product1;
    for (int i = 0; i < 3; i++)
    {
        delete[] Inv[i];
    }
    delete[] Inv;
    for (int i = 0; i < 3; i++)
    {
        delete[] Product2[i];
    }
    delete[] Product2;
    for (int i = 0; i < 3; i++)
    {
        delete[] Product3[i];
    }
    delete[] Product3;
    for (int i = 0; i < n; i++)
    {
        delete[] Y_new[i];
    }
    delete[] Y_new;
}
int main()
{
    ifstream f;
    ofstream s;
    f.open("Input2.txt");
    s.open("Output2.txt");
    // Enter the number of entries:
    int n;
    f >> n;
    double *X1 = new double[n];
    // Enter the values for x1s:
    for (int i = 0; i < n; i++)
    {
        f >> X1[i];
    }
    double *X2 = new double[n];
    // Enter the values for x2s:
    for (int i = 0; i < n; i++)
    {
        f >> X2[i];
    }
    double *Y1 = new double[n];
    // Enter the values for y1s:
    for (int i = 0; i < n; i++)
    {
        f >> Y1[i];
    }
    double *Y2 = new double[n];
    // Enter the values for y2s:
    for (int i = 0; i < n; i++)
    {
        f >> Y2[i];
    }
    double a0, a1, a2;
    s << "For First set of data points, i.e., Y1:" << endl;
    Summation(X1, X2, Y1, n, a0, a1, a2);
    s << "Through Summation Method:" << endl;
    s << "a0 = " << a0 << endl;
    s << "a1 = " << a1 << endl;
    s << "a2 = " << a2 << endl;
    a0 = 0;
    a1 = 0;
    a2 = 0;
    Matrix(X1, X2, Y1, n, a0, a1, a2);
    s << "Through Matrix Method:" << endl;
    s << "a0 = " << a0 << endl;
    s << "a1 = " << a1 << endl;
    s << "a2 = " << a2 << endl;
    a0 = 0;
    a1 = 0;
    a2 = 0;
    s << "For Second set of data points, i.e., Y2:" << endl;
    Summation(X1, X2, Y2, n, a0, a1, a2);
    s << "Through Summation Method:" << endl;
    s << "a0 = " << a0 << endl;
    s << "a1 = " << a1 << endl;
    s << "a2 = " << a2 << endl;
    a0 = 0;
    a1 = 0;
    a2 = 0;
    Matrix(X1, X2, Y2, n, a0, a1, a2);
    s << "Through Matrix Method:" << endl;
    s << "a0 = " << a0 << endl;
    s << "a1 = " << a1 << endl;
    s << "a2 = " << a2 << endl;
    delete[] X1;
    delete[] X2;
    delete[] Y1;
    delete[] Y2;
    f.close();
    s.close();
}