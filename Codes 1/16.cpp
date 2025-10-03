#include<iostream>
#include<fstream>
using namespace std;
int main(){
    int arr[7]={2,4,6,8,10,12,14};
    ofstream f;
    f.open("16.txt");
    for(int i=0;i<7;i++){
        f<<arr[i]<<" ";
    }
    f.close();
}