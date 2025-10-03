#include<iostream>
using namespace std;
void sort(int arr[],int n){
    for(int i=n-1;i>=0;i--){
        for(int j=0;j<i;j++){
            if(arr[j]>arr[j+1]){
                swap(arr[j],arr[j+1]);
            }
        }
    }
}
int main(){
    int arr[9]={6,12,4,1,9,25,12,7,3};
    sort(arr,9);
    for(int i=0;i<9;i++){
        cout<<arr[i]<<" ";
    }
}