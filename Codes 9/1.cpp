#include <iostream>
#include <math.h>
#include<fstream>
using namespace std;
pair<double, double> Summation(double *C, double *K, int n)
{
    double sigma_c = 0, sigma_k = 0, sigma_ck = 0, sigma_csqre = 0;
    for (int i = 0; i < n; i++)
    {
        C[i] = pow(C[i], -2);
    }
    for (int i = 0; i < n; i++)
    {
        K[i] = pow(K[i], -1);
    }
    for (int i = 0; i < n; i++)
    {
        sigma_c += C[i];
    }
    for (int i = 0; i < n; i++)
    {
        sigma_k += K[i];
    }
    for (int i = 0; i < n; i++)
    {
        sigma_ck += C[i] * K[i];
    }
    for (int i = 0; i < n; i++)
    {
        sigma_csqre += C[i] * C[i];
    }
    pair<double, double> ans;
    ans.second = ((n * sigma_ck) - (sigma_c * sigma_k)) / ((n * sigma_csqre) - (sigma_c * sigma_c));
    ans.first = (sigma_k / n) - ((sigma_c / n) * ans.second);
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
    double *C = new double[n];
    // Enter the values for Cs:
    for (int i = 0; i < n; i++)
    {
        f >> C[i];
    }
    double *K = new double[n];
    // Enter the values for Ks:
    for (int i = 0; i < n; i++)
    {
        f >> K[i];
    }
    pair<double, double> ans = Summation(C, K, n);
    s << "KMAX = " << pow(ans.first, -1) << endl;
    s << "CS = " << ans.second * pow(ans.first, -1) << endl;
    s << "Growth Rate corresponding to C = 2 mg/L = " << (pow(ans.first, -1) * 2 * 2) / (ans.second * pow(ans.first, -1) + 2 * 2) << endl;
    delete[] C;
    delete[] K;
    f.close();
    s.close();
}