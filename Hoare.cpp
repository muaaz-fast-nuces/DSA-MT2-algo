#include<iostream>
using namespace std;

int selectPivot(int l,int r){
    return l;
}
void printArr(int arr[],int n){
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
    
}
void QuickSort(int arr[],int l,int r){
    if(l>=r) return;
    int pivot= arr[l];
    int i = l,j=r;
    while(i<=j){
        while(i<=r && arr[i]<pivot ) i++;
        while(j>=l && arr[j]>pivot ) j--;
        if(i<j) swap(arr[i++],arr[j--]);
        else break;
    }
    QuickSort(arr,l,j);
    QuickSort(arr,j+1,r);
}
int main(){
    int arr[] = {5,2,4,3,7,6};
    QuickSort(arr,0,5);
    for(auto x:arr)cout << x << " ";
}