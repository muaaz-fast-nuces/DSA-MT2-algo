#include<iostream>
using namespace std;
const int MAX = 20;
void countingSort(int exp,int arr[],int n){
    int frequency[10]={0};
    for (int i = 0; i < n; i++)
    {
        frequency[(arr[i]/exp) %10]++;
    }
    for (int i = 1; i < 10; i++)
    {
        frequency[i]+= frequency[i-1];
    }
    int temp[MAX];
    for (int i = n-1; i >=0; i--)
    {
        temp [--frequency[(arr[i]/exp)%10]] = arr[i];
    }
    for (int i = 0; i < n; i++)
    {
        arr[i]= temp[i];
    }
  
    
    
    
}
void radixSort(int arr[],int n){
    int maximum =-1;
    for(int i=0;i<n;i++){
        maximum = max(maximum,arr[i]); 
    }
    int exp=1;
    while ((maximum/exp) > 0){
        exp *= 10;
    }
 
    
}

int main(){
    int arr[]={5,6,234,56,324,23,7,34,4,4,4,2};
    radixSort(arr,sizeof(arr)/sizeof(arr[0]));
    for(auto x:arr) cout << x << " ";

    return 0;
}