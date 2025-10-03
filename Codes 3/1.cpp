#include<iostream>
#include<fstream>
using namespace std;
int main(){
    ifstream f;
    ofstream s;
    f.open("Input1.txt");
    s.open("Output1.txt");
//Taking input for the number of equations
    int n;f>>n;
    double **A = new double*[n];
    for(int i=0;i<n;i++){
        A[i] = new double[n];
    }
    double *B = new double[n];
//Taking entries for the matrix A
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            f>>A[i][j];
        }
    }
    s<<"A:"<<endl;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            s<<A[i][j]<<" ";
        }
        s<<endl;
    }
//Taking entries for the matrix B
    for(int i=0;i<n;i++){
        f>>B[i];
    }
    s<<"B:"<<endl;
    for(int i=0;i<n;i++){
        s<<B[i]<<endl;
    }
    double **AB = new double*[n];
    for(int i=0;i<n;i++){
        AB[i] = new double[n+1];
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            AB[i][j] = A[i][j];
        }
    }
    for(int i=0;i<n;i++){
        AB[i][n] = B[i];
    }
    s<<"A|B:"<<endl;
    for(int i=0;i<n;i++){
        for(int j=0;j<n+1;j++){
            s<<AB[i][j]<<" ";
        }
        s<<endl;
    }
    for(int k=0;k<n-1;k++){
        int p=k;
        double big = AB[k][k];
        for(int i=k+1;i<n;i++){
            if(AB[i][k]>big){
                big = AB[i][k];
                p=i;
            }
        }
        if(p!=k){
            for(int i=k;i<n+1;i++){
                swap(AB[k][i],AB[p][i]);
            }
        }
        for(int i=k+1;i<n;i++){
            double temp = AB[i][k]/AB[k][k];
            for(int j=k;j<n+1;j++){
                AB[i][j] = AB[i][j] - (AB[k][j] * temp);
            }
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            A[i][j] = AB[i][j];
        }
    }
    for(int i=0;i<n;i++){
        B[i] = AB[i][n];
    }
    double* X = new double[n];
    X[n-1] = B[n-1]/A[n-1][n-1];
    for(int i=n-2;i>=0;i--){
        int j=n-1;
        double sub=0;
        while(j>i){
            sub += A[i][j] * X[j];
            j--;
        }
            X[i] = (B[i]-sub)/A[i][i];
    }
    s<<"X:"<<endl;
    for(int i=0;i<n;i++){
        s<<X[i]<<endl;
    }
    for(int i=0;i<n;i++){
        delete[] A[i];
    }
    for(int i=0;i<n;i++){
        delete[] A[i];
    }
    delete[] A;
    delete[] B;
    for(int i=0;i<n;i++){
        delete[] AB[i];
    }
    delete[] AB;
    delete[] X;
    f.close();
    s.close();
}