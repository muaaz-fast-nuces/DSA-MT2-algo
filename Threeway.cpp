#include <iostream>
using namespace std;

int selectPivot (int l, int r){
    return l + std::rand() % (r - l + 1);
}
void QuickSort(int arr[],int l,int r){
    if(l>=r) return;
    // ThreeWay Partition
    int pi = selectPivot(l,r);
    int pivot = arr[pi];
    int ls=l,e=l,gt=r;
    while (e<=gt)
    {
        if(arr[e] ==pivot) e++;
        else if(arr[e]<pivot){
            swap(arr[ls++],arr[e++]);
        }
        else{
            swap(arr[e],arr[gt--]);
        }
    }
    QuickSort(arr,gt+1,r);
    QuickSort(arr,l,ls-1);
}

int main(){
    int arr[]={4,4,4,4,4,4,4};
    QuickSort(arr,0,sizeof(arr)/sizeof(arr[0])-1);
    for(auto x: arr) cout << x << " ";
}