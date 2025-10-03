#include<iostream>
#include<math.h>
#include<iomanip>
using namespace std;
float forward_sum(int n){
    float sum=0;
    for(int i=1;i<=n;i++){
        sum+=1/pow(i,4);
    }
    return sum;
}
float backward_sum(int n){
    float sum=0;
    for(int i=n;i>=1;i--){
        sum+=1/pow(i,4);
    }
    return sum;
}
int main(){
    cout<<setprecision(20);
    cout<<"Forward Sum:"<<endl;
    cout<<forward_sum(10000)<<endl;
    cout<<"Backward Sum:"<<endl;
    cout<<backward_sum(10000)<<endl;
    float pi = 2*asin(1.0);
    float t = pow(pi,4)/90.0;
    cout<<"True value:"<<endl;
    cout<<t<<endl;
    cout<<"True percent relative error in case of forward sum:"<<endl;
    cout<<(abs(forward_sum(10000)-t)*100/t)<<" %"<<endl;
    cout<<"True percent relative error in case of backward sum:"<<endl;
    cout<<(abs(backward_sum(10000)-t)*100/t)<<" %"<<endl;
}