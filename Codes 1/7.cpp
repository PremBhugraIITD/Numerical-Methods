#include<iostream>
#include<typeinfo>
using namespace std;
float typecasting(int n){
    float f = n;
    return f;
}
int main(){
    int n = 8;
    cout<<typeid(n).name()<<endl;
    cout<<typeid(typecasting(n)).name()<<endl;
}