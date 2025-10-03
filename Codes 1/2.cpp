#include<iostream>
using namespace std;
void fibonacci(int n){ 
    int a =0 ;
    int b = 1;
    cout<<0<<" ";
    for(int i =0; i<n;i++){
        cout<<b<<" ";
        int temp = a;
        a=b;
        b+=temp;
    }
}
int main(){
    int n;cin>>n;
    fibonacci(n);
}