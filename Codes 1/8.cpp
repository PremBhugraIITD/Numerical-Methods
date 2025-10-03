#include<iostream>
using namespace std;
int linearSearch(int *arr,int n,int target){
    for(int i=0;i<n;i++){
        if(*(arr+i)==target){
            return i;
        }
    }
    return -1;
}
int main(){
    int arr[7]={5,75,87,2,4,75,901};
    cout<<linearSearch(arr,7,75)<<endl;
}