#include<iostream>
#include<limits.h>
#include<math.h>
#include<fstream>
using namespace std;
void Transpose(double **A,int m,int n,double **A_trans){
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            A_trans[j][i] = A[i][j];
        }
    }
}
void Multiply(double **A,double **B,int m,int n,int p,double **Product){
    for(int i=0;i<m;i++){
        for(int j=0;j<p;j++){
            double sum=0;
            for(int k=0;k<n;k++){
                sum+=A[i][k]*B[k][j];
            }
            Product[i][j] = sum;
        }
    }
}
void gauss_elimination(double **A, double *B, double *X,int n)
{
    double **AB = new double *[n];
    for (int i = 0; i < n; i++)
    {
        AB[i] = new double[n+1];
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            AB[i][j] = A[i][j];
        }
    }
    for (int i = 0; i < n; i++)
    {
        AB[i][n] = B[i];
    }
    for (int k = 0; k < n-1; k++)
    {
        int p = k;
        double big = AB[k][k];
        for (int i = k + 1; i < n; i++)
        {
            if (AB[i][k] > big)
            {
                big = AB[i][k];
                p = i;
            }
        }
        if (p != k)
        {
            for (int i = k; i < n+1; i++)
            {
                swap(AB[k][i], AB[p][i]);
            }
        }
        for (int i = k + 1; i < n; i++)
        {
            double temp = AB[i][k] / AB[k][k];
            for (int j = k; j < n+1; j++)
            {
                AB[i][j] = AB[i][j] - (AB[k][j] * temp);
            }
        }
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            A[i][j] = AB[i][j];
        }
    }
    for (int i = 0; i < n; i++)
    {
        B[i] = AB[i][n];
    }
    X[n-1] = B[n-1] / A[n-1][n-1];
    for (int i = n-2; i >= 0; i--)
    {
        int j = n-1;
        double sub = 0;
        while (j > i)
        {
            sub += A[i][j] * X[j];
            j--;
        }
        X[i] = (B[i] - sub) / A[i][i];
    }
    for (int i = 0; i < n; i++)
    {
        delete[] AB[i];
    }
    delete[] AB;
}
void GaussNewton(double *X,double*Y,double *A,double *deltaA,int n){
    double ** D = new double*[n];
    for(int i=0;i<n;i++){
        D[i] = new double[1];
    }
    for(int i=0;i<n;i++){
        D[i][0] = Y[i] - (A[0]*X[i]*exp(A[1]*X[i]));
    }
    double **Z = new double*[n];
    for(int i=0;i<n;i++){
        Z[i] = new double[2];
    }
    for(int i=0;i<n;i++){
        Z[i][0] = X[i]*exp(A[1]*X[i]);
        Z[i][1] = A[0]*X[i]*X[i]*exp(A[1]*X[i]);
    }
    double **Z_trans = new double*[2];
    for(int i=0;i<2;i++){
        Z_trans[i] = new double[n];
    }
    Transpose(Z,n,2,Z_trans);
    double** P1 = new double*[2];
    for(int i=0;i<2;i++){
        P1[i] = new double[2];
    }
    Multiply(Z_trans,Z,2,n,2,P1);
    double** P2 = new double*[2];
    for(int i=0;i<2;i++){
        P2[i] = new double[1];
    }
    Multiply(Z_trans,D,2,n,1,P2);
    double *P = new double[2];
    for(int i=0;i<2;i++){
        P[i] = P2[i][0];
    }
    gauss_elimination(P1,P,deltaA,2);
    for(int i=0;i<n;i++){ 
        delete[] D[i];
    }
    delete[] D;
    for(int i=0;i<n;i++){ 
        delete[] Z[i];
    }
    delete[] Z;
    for(int i=0;i<2;i++){ 
        delete[] Z_trans[i];
    }
    delete[] Z_trans;
    for(int i=0;i<2;i++){ 
        delete[] P1[i];
    }
    delete[] P1;
    for(int i=0;i<2;i++){ 
        delete[] P2[i];
    }
    delete[] P2;
    delete[] P;
}
int main(){
    ifstream f;
    ofstream s;
    f.open("Input2.txt");
    s.open("Output2.txt");
    //Enter the number of data points:
    int n;f>>n;
    //"Enter the value of initial guesses for Alpha4 and Beta4:
    double *A_new = new double[2];
    for(int i=0;i<2;i++){
        f>>A_new[i];
    }
    //Enter the values for Xs:
    double *X = new double[n];
    for(int i=0;i<n;i++){
        f>>X[i];
    }
    //Enter the values for Ys:
    double *Y = new double[n];
    for(int i=0;i<n;i++){
        f>>Y[i];
    }
    double alpha_error=INT_MAX;
    double beta_error=INT_MAX;
    int t=0;
    while(max(alpha_error,beta_error)>1e-5){
        double* A_old = new double[2];
        for(int i=0;i<2;i++){
            A_old[i] = A_new[i];
        }
        double* deltaA = new double[2];
        t++;
        GaussNewton(X,Y,A_old,deltaA,n);
        alpha_error = abs(deltaA[0]/A_old[0]); 
        beta_error = abs(deltaA[1]/A_old[1]);
        for(int i=0;i<2;i++){
            A_new[0] = A_old[0] + deltaA[0];
            A_new[1] = A_old[1] + deltaA[1];
        }
        delete[] A_old;
        delete[] deltaA;
    }
    s<<"Alpha4 = "<<A_new[0]<<endl;
    s<<"Beta4 = "<<A_new[1]<<endl;
    s<<"Number of iterations takes = "<<t<<endl;
    delete[] A_new;
    delete[] X;
    delete[] Y;
    f.close();
    s.close();
}