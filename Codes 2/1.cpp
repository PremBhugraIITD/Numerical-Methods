#include<iostream>
#include<math.h>
#include<iomanip>
#define pi 2*asin(1.0)
using namespace std;
long long int factorial(int n){
    if(n==0){
        return 1;
    }
    return n*factorial(n-1);
}
int number_of_terms(double x){
    int i = 0;
    double cosine = cos(x);
    cout<<"Actual value of cos(0.3*pi): "<<cosine<<endl;
    double res = 0;
    while(round(res*100000000)-round(cosine*100000000)!=0){
        cout<<"Calculated value of cos(0.3*pi) when number of terms used is "<<i<<" = "<<res<<endl;
        res+=(pow(x,2*i)/(1.0*factorial(2*i)))*pow(-1,i);
        i++;
    }
    cout<<"Calculated value of cos(0.3*pi) when number of terms used is "<<i<<" = "<<res<<endl;
    return i;
}
int main(){
    double x = 0.3*pi;
    cout<<setprecision(9);
    cout<<"pi value used: "<<pi<<endl;
    cout<<"Number of terms of the Mclaurian series used: "<<number_of_terms(x)<<endl;
}