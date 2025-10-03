#include <iostream>
#include<math.h>
#include<fstream>
using namespace std;

double RMSE(double* errors,int n){
    double sum = 0;
    for(int i=0;i<n;i++){
        sum+=errors[i]*errors[i];
    }
    return pow(sum/n,0.5);
}

double* jacobi(int n,double** A,double* B,double* guess,int &n1){
    double* ans = new double[n];
    double* errors = new double[n];
    for(int i=0;i<n;i++){
        ans[i] = guess[i];
    }
    do{
        n1++;
        for(int i=0;i<n;i++){
            guess[i] = ans[i];
        }
        for(int i=0;i<n;i++){
            double sum = 0;
            for(int j=0;j<n;j++){
                if(i==j){
                    continue;
                }
                sum+=A[i][j]*guess[j];
            }
            ans[i] = (B[i]-sum)/A[i][i];
        }
        for(int i=0;i<n;i++){
            errors[i] = abs(guess[i] - ans[i]);
        }
    }while(RMSE(errors,n)>1e-10);
    for(int i=0;i<n;i++){
        guess[i] = ans[i];
    }
    delete[] ans;
    delete[] errors;
    return guess;
}

double* gauss_seidel1(int n,double** A,double* B,double* guess,int &n2){
    double* ans = new double[n];
    double* errors = new double[n];
    for(int i=0;i<n;i++){
        ans[i] = guess[i];
    }
    do{
        n2++;
        for(int i=0;i<n;i++){
            double x_old;
            double sum = 0;
            for(int j=0;j<n;j++){
                if(i==j){
                    continue;
                }
                sum+=A[i][j]*ans[j];
            }
            x_old = ans[i];
            ans[i] = (B[i]-sum)/A[i][i];
            errors[i] = abs(ans[i] - x_old);
        }
    }while(RMSE(errors,n)>1e-10);
    for(int i=0;i<n;i++){
        guess[i] = ans[i];
    }
    delete[] ans;
    delete[] errors;
    return guess;
}

double SOR(double lambda,double x_old,double x_new){
    double ans = (lambda*x_new) + (1.0 - lambda)*x_old;
    return ans;
}

double* gauss_seidel2(int n,double** A,double* B,double* guess,double l,int &n3){
    double* ans = new double[n];
    double* errors = new double[n];
    for(int i=0;i<n;i++){
        ans[i] = guess[i];
    }
    do{
        n3++;
        for(int i=0;i<n;i++){
            double x_old;
            double sum = 0;
            for(int j=0;j<n;j++){
                if(i==j){
                    continue;
                }
                sum+=A[i][j]*ans[j];
            }
            x_old = ans[i];
            ans[i] = (B[i]-sum)/A[i][i];
            ans[i] = SOR(l,x_old,ans[i]);
            errors[i] = abs(ans[i] - x_old);
        }
    }while(RMSE(errors,n)>1e-10);
    for(int i=0;i<n;i++){
        guess[i] = ans[i];
    }
    delete[] ans;
    delete[] errors;
    return guess;
}

int main(){
    ifstream f;
    ofstream s;
    f.open("Input.txt");
    s.open("Output.txt");
//Enter the number of equations
    int n;f>>n;
    double** A = new double*[n];
    for(int i=0;i<n;i++){
        A[i] = new double[n];
    }
//Enter the elements for matrix A
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            f>>A[i][j];
        }
    }
    s<<"The matrix A is:"<<endl;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            s<<A[i][j]<<" ";
        }
        s<<endl;
    }
    double* B = new double[n];
//Enter the elements for matrix B
    for(int i=0;i<n;i++){
        f>>B[i];
    }
    s<<"The matrix B is:"<<endl;
    for(int i=0;i<n;i++){
        s<<B[i]<<endl;
    }
    double* initial_guess1 = new double[n];
//Enter the values for the initial guess
    for(int i=0;i<n;i++){
        f>>initial_guess1[i];
    }
    double* initial_guess2 = new double[n];
    for(int i=0;i<n;i++){
        initial_guess2[i] = initial_guess1[i];
    }
    double* initial_guess3 = new double[n];
    for(int i=0;i<n;i++){
        initial_guess3[i] = initial_guess2[i];
    }
    double* X1 = new double[n];
    int n1=0;
    X1 = jacobi(n,A,B,initial_guess1,n1);
    s<<"The solution matrix obtained through Jacobi's method is:"<<endl;
    for(int i=0;i<n;i++){
        s<<X1[i]<<endl;
    }
    s<<"Number of iterations taken = "<<n1<<endl;
    double* X2 = new double[n];
    int n2=0;
    X2 = gauss_seidel1(n,A,B,initial_guess2,n2);
    s<<"The solution matrix obtained through Gauss - Seidel's method (without using SOR) is:"<<endl;
    for(int i=0;i<n;i++){
        s<<X2[i]<<endl;
    }
    s<<"Number of iterations taken = "<<n2<<endl;
//Enter the value of the weighting factor
    double l;f>>l;
    double* X3 = new double[n];
    int n3=0;
    X3 = gauss_seidel2(n,A,B,initial_guess3,l,n3);
    s<<"The solution matrix obtained through Gauss - Seidel's method (using SOR) is:"<<endl;
    for(int i=0;i<n;i++){
        s<<X3[i]<<endl;
    }
    s<<"Number of iterations taken = "<<n3<<endl;
    for(int i=0;i<n;i++){
        delete[] A[i];
    }
    delete[] A;
    delete[] B;
    delete[] initial_guess1;
    delete[] initial_guess2;
    delete[] initial_guess3;
    delete[] X1;
    delete[] X2;
    delete[] X3;
    f.close();
    s.close();
}