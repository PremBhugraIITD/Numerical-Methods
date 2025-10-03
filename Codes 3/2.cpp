#include<iostream>
#include<fstream>
using namespace std;
int main(){
    ifstream f;
    ofstream s;
    f.open("Input2.txt");
    s.open("Output2.txt");
//Taking input for the number of equations
    int n;f>>n;
    double **A = new double*[n];
    for(int i=0;i<n;i++){
        A[i] = new double[n];
    }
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
    double *B = new double[n];
//Taking entries for the matrix B
    for(int i=0;i<n;i++){
        f>>B[i];
    }
    s<<"B:"<<endl;
    for(int i=0;i<n;i++){
        s<<B[i]<<endl;
    }
    double **I = new double*[n];
    for(int i=0;i<n;i++){
        I[i] = new double[n];
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            I[i][j] = i==j ? 1 : 0;
        }
    }
    s<<"I:"<<endl;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            s<<I[i][j]<<" ";
        }
        s<<endl;
    }
    double **ABI = new double*[n];
    for(int i=0;i<n;i++){
        ABI[i] = new double[2*n + 1];
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            ABI[i][j] = A[i][j];
        }
    }
    for(int i=0;i<n;i++){
        ABI[i][n] = B[i];
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            ABI[i][j+n+1] = I[i][j];
        }
    }
    s<<"A|B|I:"<<endl;
    for(int i=0;i<n;i++){
        for(int j=0;j<2*n+1;j++){
            s<<ABI[i][j]<<" ";
        }
        s<<endl;
    }
    for(int k=0;k<n;k++){
        int p=k;
        double pivot = ABI[k][k];
        if(pivot ==0){
            for(int i=k+1;i<n;i++){
                if(ABI[i][k]!=0){
                    pivot = ABI[i][k];
                    p = i;
                    break;
                }
            }
            if(p!=k){
                for(int i=0;i<2*n+1;i++){
                    swap(ABI[k][i],ABI[p][i]);
                }
            }
        }
        double denominator = ABI[k][k];
        for(int i=0;i<2*n+1;i++){
            ABI[k][i] = ABI[k][i]/denominator;
        }
        for(int i=0;i<n;i++){
            if(i==k){
                continue;
            }
        double temp = ABI[i][k]/ABI[k][k];
            for(int j=0;j<2*n+1;j++){
                ABI[i][j] = ABI[i][j] - temp * ABI[k][j];
            }
        }
    }
    double *X = new double[n];
    for(int i=0;i<n;i++){
        X[i] = ABI[i][n];
    }
    s<<"X:"<<endl;
    for(int i=0;i<n;i++){
        s<<X[i]<<endl;
    }
//-11, 5,4 
    double **A_inv = new double*[n];
    for(int i=0;i<n;i++){
        A_inv[i] = new double[n];
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            A_inv[i][j] = ABI[i][j+n+1];
        }
    }
    s<<"Inverse of A:"<<endl;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            s<<A_inv[i][j]<<" ";
        }
        s<<endl;
    }
    double **Product = new double*[n];
    for(int i=0;i<n;i++){
        Product[i] = new double[n];
    }    
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            for(int k=0;k<n;k++){
                Product[i][j]+=A[i][k]*A_inv[k][j];
            }
            if(Product[i][j] < 1e-5){
                Product[i][j] = 0;
            }
        }
    }
    s<<"matrix A multiplied by matrix B:"<<endl;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            s<<Product[i][j]<<" ";
        }
        s<<endl;
    }
    for(int i=0;i<n;i++){
        delete[] A[i];
    }
    delete[] A;
    delete[] B;
    for(int i=0;i<n;i++){
        delete[] I[i];
    }
    delete[] I;
    for(int i=0;i<n;i++){
        delete [] ABI[i];
    }
    delete ABI;
    delete[] X;
    for(int i=0;i<n;i++){
        delete[] A_inv[i];
    }
    delete[] A_inv;
    for(int i=0;i<n;i++){
        delete[] Product[i];
    }
    delete[] Product;
    f.close();
    s.close();
}