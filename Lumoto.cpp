// Lumuto partition scheme's variant quick sort

#include <iostream>
using namespace std;

int choosePivot(int arr[],int l,int r){
    int mid = l+(r-l)/2;
    if(arr[l] > arr[mid]) swap(arr[l],arr[mid]);
    if(arr[r] < arr[mid]) swap(arr[r],arr[mid]);
    if(arr[r] < arr[l]) swap(arr[r],arr[l]);
    return mid;
}
int randomPivot(int arr[],int l , int r){
    return (std::rand() % r) + l;
}

int LomutoPartition(int arr[],int l,int r){
    
    int pivotidx = choosePivot(arr,l,r); //pick whatever
    swap(arr[pivotidx],arr[r]); // always places at the end
    int pivot = arr[r];
    int i=l-1; // the pointer to locate the pivot's position - 1 where every element before it is less than pivot and every element equals to or greater than pivot in its right side
    for (int j = l; j < r; j++){
        if(arr[j] < pivot){
            i++;
            swap(arr[i],arr[j]);
        }
        
    }
    swap(arr[i+1],arr[r]);
    return i+1;
}
int HoarePartition(int arr[],int l,int r){
    
    int pivotidx = choosePivot(arr,l,r); //pick whatever
    int pivot = arr[pivotidx];
    int i = l-1, j=r+1;
    while(true){
        while(i<r && arr[++i] < pivot ){}
        while(j>l && arr[--j] > pivot) {}
        if(i<j) swap(arr[i],arr[j]);
        else break;
    }
    return j;
}
pair<int,int> TDF(int arr[],int l ,int r){
    int pivotIdx = randomPivot(arr,l,r);
    int pivot = arr[pivotIdx];
    int lo = l,m=l, hi=r;
    while(m <=hi){
        if(arr[m]==pivot) m++;
        else if(arr[m] > pivot) swap(arr[m],arr[hi--]);
        else swap(arr[m++],arr[lo++]);
    } 
    return {lo,hi};
}

void quickSort(int arr[],int l,int r ){
    if(l>=r) return;
    
    auto [lo,hi] = TDF(arr,l,r);
    quickSort(arr,l,lo-1);
    quickSort(arr,hi+1,r);
}

int main(){
    int arr[] = {3,4,5,6,2,2,48,62,1};
    int n = sizeof(arr)/sizeof(arr[0]);
    quickSort(arr,0,n-1);
    for(auto x:arr) cout << x << " ";

}