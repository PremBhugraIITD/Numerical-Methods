#include<iostream>
using namespace std;
void Calculate(float a,float b){
    cout<<a+b<<" "<<a-b<<" "<<a*b<<" "<<a/b;
}
int main(){
    float a,b;cin>>a>>b;
    Calculate(a,b);
}