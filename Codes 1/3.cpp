#include<iostream>
using namespace std;
void Calculate(int a,int b){
    cout<<a+b<<" "<<a-b<<" "<<a*b<<" "<<a/b;
}
int main(){
    int a,b;cin>>a>>b;
    Calculate(a,b);
}