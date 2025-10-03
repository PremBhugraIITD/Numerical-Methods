#include<iostream>
#include<fstream>
#include<string>
using namespace std;
int main(){
    ifstream f;
    f.open("14 and 15.txt");
    string name;
    int marks;
    while(f.eof()==0){
        f>>name;
        f>>marks;
        cout<<name<<" "<<marks<<endl;
    }
    f.close();
}