#include<iostream>
#include<fstream>
using namespace std;
int main(){
    int n;cin>>n;
    ofstream f;
    f.open("14 and 15.txt");
    string name;
    int marks;
    int m=n;
    for(int i=0;i<n;i++){
        cin>>name>>marks;
        f<<name<<": "<<marks;
        m--;
        if(m==0){
            break;
        }
        f<<endl;
    }
    f.close();
}