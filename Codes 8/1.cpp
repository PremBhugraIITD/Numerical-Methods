#include <iostream>
#include <math.h>
#include <fstream>
using namespace std;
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
pair<double, double> Summation1(double *X, double *Y, int n, double &r)
{
    double sigma_x = 0, sigma_y = 0, sigma_xy = 0, sigma_xsqre = 0;
    for (int i = 0; i < n; i++)
    {
        sigma_x += X[i];
    }
    for (int i = 0; i < n; i++)
    {
        sigma_y += Y[i];
    }
    for (int i = 0; i < n; i++)
    {
        sigma_xy += X[i] * Y[i];
    }
    for (int i = 0; i < n; i++)
    {
        sigma_xsqre += X[i] * X[i];
    }
    pair<double, double> ans;
    ans.second = ((n * sigma_xy) - (sigma_x * sigma_y)) / ((n * sigma_xsqre) - (sigma_x * sigma_x));
    ans.first = (sigma_y / n) - ((sigma_x / n) * ans.second);
    double St = 0;
    for (int i = 0; i < n; i++)
    {
        St += pow(Y[i] - (sigma_y / n), 2);
    }
    double Sr = 0;
    for (int i = 0; i < n; i++)
    {
        Sr += pow(Y[i] - ans.first - (ans.second * X[i]), 2);
    }
    r = sqrt((St - Sr) / St);
    return ans;
}
pair<double, double> Matrix1(double *X, double *Y, int n, double &r)
{
    double **X_new = new double *[n];
    for (int i = 0; i < n; i++)
    {
        X_new[i] = new double[2];
    }
    for (int i = 0; i < n; i++)
    {
        X_new[i][0] = 1;
        X_new[i][1] = X[i];
    }
    double **X_new_trans = new double *[2];
    for (int i = 0; i < 2; i++)
    {
        X_new_trans[i] = new double[n];
    }
    Transpose(X_new, n, 2, X_new_trans);
    double **Product1 = new double *[2];
    for (int i = 0; i < 2; i++)
    {
        Product1[i] = new double[2];
    }
    Multiply(X_new_trans, X_new, 2, n, 2, Product1);
    double **Inv = new double *[2];
    for (int i = 0; i < 2; i++)
    {
        Inv[i] = new double[2];
    }
    Inverse(Product1, Inv, 2);
    double **Product2 = new double *[2];
    for (int i = 0; i < 2; i++)
    {
        Product2[i] = new double[n];
    }
    Multiply(Inv, X_new_trans, 2, 2, n, Product2);
    double **Product3 = new double *[2];
    for (int i = 0; i < 2; i++)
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
    Multiply(Product2, Y_new, 2, n, 1, Product3);
    pair<double, double> ans;
    ans.first = Product3[0][0];
    ans.second = Product3[1][0];
    for (int i = 0; i < n; i++)
    {
        delete[] X_new[i];
    }
    delete[] X_new;
    for (int i = 0; i < 2; i++)
    {
        delete[] X_new_trans[i];
    }
    delete[] X_new_trans;
    for (int i = 0; i < 2; i++)
    {
        delete[] Product1[i];
    }
    delete[] Product1;
    for (int i = 0; i < 2; i++)
    {
        delete[] Inv[i];
    }
    delete[] Inv;
    for (int i = 0; i < 2; i++)
    {
        delete[] Product2[i];
    }
    delete[] Product2;
    for (int i = 0; i < 2; i++)
    {
        delete[] Product3[i];
    }
    delete[] Product3;
    for (int i = 0; i < n; i++)
    {
        delete[] Y_new[i];
    }
    delete[] Y_new;
    double sigma_y = 0;
    for (int i = 0; i < n; i++)
    {
        sigma_y += Y[i];
    }
    double St = 0;
    for (int i = 0; i < n; i++)
    {
        St += pow(Y[i] - (sigma_y / n), 2);
    }
    double Sr = 0;
    for (int i = 0; i < n; i++)
    {
        Sr += pow(Y[i] - ans.first - (ans.second * X[i]), 2);
    }
    r = sqrt((St - Sr) / St);
    return ans;
}
pair<double, double> Summation2(double *X, double *Y, int n, double &r)
{
    double sigma_x = 0, sigma_y = 0, sigma_xy = 0, sigma_ysqre = 0;
    for (int i = 0; i < n; i++)
    {
        sigma_x += X[i];
    }
    for (int i = 0; i < n; i++)
    {
        sigma_y += Y[i];
    }
    for (int i = 0; i < n; i++)
    {
        sigma_xy += X[i] * Y[i];
    }
    for (int i = 0; i < n; i++)
    {
        sigma_ysqre += Y[i] * Y[i];
    }
    pair<double, double> ans;
    ans.second = ((n * sigma_xy) - (sigma_x * sigma_y)) / ((n * sigma_ysqre) - (sigma_y * sigma_y));
    ans.first = (sigma_x / n) - ((sigma_y / n) * ans.second);
    double St = 0;
    for (int i = 0; i < n; i++)
    {
        St += pow(X[i] - (sigma_x / n), 2);
    }
    double Sr = 0;
    for (int i = 0; i < n; i++)
    {
        Sr += pow(X[i] - ans.first - (ans.second * Y[i]), 2);
    }
    r = sqrt((St - Sr) / St);
    return ans;
}
pair<double, double> Matrix2(double *X, double *Y, int n, double &r)
{
    double **Y_new = new double *[n];
    for (int i = 0; i < n; i++)
    {
        Y_new[i] = new double[2];
    }
    for (int i = 0; i < n; i++)
    {
        Y_new[i][0] = 1;
        Y_new[i][1] = Y[i];
    }
    double **Y_new_trans = new double *[2];
    for (int i = 0; i < 2; i++)
    {
        Y_new_trans[i] = new double[n];
    }
    Transpose(Y_new, n, 2, Y_new_trans);
    double **Product1 = new double *[2];
    for (int i = 0; i < 2; i++)
    {
        Product1[i] = new double[2];
    }
    Multiply(Y_new_trans, Y_new, 2, n, 2, Product1);
    double **Inv = new double *[2];
    for (int i = 0; i < 2; i++)
    {
        Inv[i] = new double[2];
    }
    Inverse(Product1, Inv, 2);
    double **Product2 = new double *[2];
    for (int i = 0; i < 2; i++)
    {
        Product2[i] = new double[n];
    }
    Multiply(Inv, Y_new_trans, 2, 2, n, Product2);
    double **Product3 = new double *[2];
    for (int i = 0; i < 2; i++)
    {
        Product3[i] = new double[1];
    }
    double **X_new = new double *[n];
    for (int i = 0; i < n; i++)
    {
        X_new[i] = new double[1];
    }
    for (int i = 0; i < n; i++)
    {
        X_new[i][0] = X[i];
    }
    Multiply(Product2, X_new, 2, n, 1, Product3);
    pair<double, double> ans;
    ans.first = Product3[0][0];
    ans.second = Product3[1][0];
    for (int i = 0; i < n; i++)
    {
        delete[] Y_new[i];
    }
    delete[] Y_new;
    for (int i = 0; i < 2; i++)
    {
        delete[] Y_new_trans[i];
    }
    delete[] Y_new_trans;
    for (int i = 0; i < 2; i++)
    {
        delete[] Product1[i];
    }
    delete[] Product1;
    for (int i = 0; i < 2; i++)
    {
        delete[] Inv[i];
    }
    delete[] Inv;
    for (int i = 0; i < 2; i++)
    {
        delete[] Product2[i];
    }
    delete[] Product2;
    for (int i = 0; i < 2; i++)
    {
        delete[] Product3[i];
    }
    delete[] Product3;
    for (int i = 0; i < n; i++)
    {
        delete[] X_new[i];
    }
    delete[] X_new;
    double sigma_x = 0;
    for (int i = 0; i < n; i++)
    {
        sigma_x += X[i];
    }
    double St = 0;
    for (int i = 0; i < n; i++)
    {
        St += pow(X[i] - (sigma_x / n), 2);
    }
    double Sr = 0;
    for (int i = 0; i < n; i++)
    {
        Sr += pow(X[i] - ans.first - (ans.second * Y[i]), 2);
    }
    r = sqrt((St - Sr) / St);
    return ans;
}
int main()
{
    ifstream f;
    ofstream s;
    f.open("Input1.txt");
    s.open("Output1.txt");
    // Enter the number of entries:
    int n;
    f >> n;
    double *X = new double[n];
    // Enter the values for xs:
    for (int i = 0; i < n; i++)
    {
        f >> X[i];
    }
    double *Y = new double[n];
    // Enter the values for ys:
    for (int i = 0; i < n; i++)
    {
        f >> Y[i];
    }
    double r = 0;
    s << "For y as dependent variable:" << endl;
    s << "Through Summation Method:" << endl;
    pair<double, double> ans1 = Summation1(X, Y, n, r);
    s << "a0 = " << ans1.first << endl;
    s << "a1 = " << ans1.second << endl;
    s << "Correlation Coefficient = r = " << r << endl;
    r = 0;
    s << "Through Matrix Method:" << endl;
    pair<double, double> ans2 = Matrix1(X, Y, n, r);
    s << "a0 = " << ans2.first << endl;
    s << "a1 = " << ans2.second << endl;
    s << "Correlation Coefficient = r = " << r << endl;
    r = 0;
    s << "For x as dependent variable:" << endl;
    s << "Through Summation Method:" << endl;
    pair<double, double> ans3 = Summation2(X, Y, n, r);
    s << "b0 = " << ans3.first << endl;
    s << "b1 = " << ans3.second << endl;
    s << "Correlation Coefficient = r = " << r << endl;
    r = 0;
    s << "Through Matrix Method:" << endl;
    pair<double, double> ans4 = Matrix2(X, Y, n, r);
    s << "b0 = " << ans4.first << endl;
    s << "b1 = " << ans4.second << endl;
    s << "Correlation Coefficient = r = " << r << endl;
    delete[] X;
    delete[] Y;
    f.close();
    s.close();
}