#include<iostream>
using namespace std;
string result(char grade){
    if(grade=='A' || grade=='B' || grade=='C' || grade=='D'){
        return "Passed";
    }
    else{
        return "Failed";
    }
}
int main(){
    char grade;cin>>grade;
    cout<<result(grade)<<endl;
}