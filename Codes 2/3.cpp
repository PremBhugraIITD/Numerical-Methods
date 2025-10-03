#include<iostream>
#include<math.h>
#include<iomanip>
using namespace std;
int main(){
    int a = 5;
    cout<<setprecision(7);
    double t = pow(a,0.5);
    cout<<"True value of square root: "<<endl;
    cout<<t<<endl;
    double x = 0.005;
    double old_x = 0;
    int i=0;
    while(abs(x - old_x)/x >= 1e-6){
        cout<<"Calculated value of square root for iteration "<<i<<": "<<x<<endl;
        cout<<"True percent relative error: "<<(abs(t-x)*100)/t<<endl;
        cout<<"Approximate percent relative error: "<<(abs(x - old_x)*100)/x<<endl;
        old_x = x;
        x = (x + (a/x))/2;
        i++;
    }
    cout<<"Calculated value of square root for iteration "<<i<<": "<<x<<endl;
    cout<<"True percent relative error: "<<(abs(t-x)*100)/t<<endl;
    cout<<"Approximate percent relative error: "<<(abs(x - old_x)*100)/x<<endl;
}