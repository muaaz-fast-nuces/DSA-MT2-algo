#include <bits/stdc++.h>
using namespace std;

void solve() {

}

int main() {
    int arr[]={9,8,7,6,5,4,3,2,1,10,11,12};
    int n = sizeof(arr)/sizeof(arr[0]);
    int temp[14]={};
 
    for (int sz = 2; sz / 2 <= n; sz *= 2) {
        for (int i = 0; i < n; i += sz) {
            int l1 = min(n, i + sz / 2);
            int l2 = min(n, i + sz);
            if (l1 >= l2) continue;

            int i1 = i, i2 = l1, j = 0;
            while (i1 < l1 && i2 < l2) {
                if (arr[i1] <= arr[i2]) temp[j++] = arr[i1++];
                else temp[j++] = arr[i2++];
            }
            while (i1 < l1) temp[j++] = arr[i1++];
            while (i2 < l2) temp[j++] = arr[i2++];

            for (int k = 0; k < j; ++k) {
                arr[i + k] = temp[k];
            }
        }
    }
    for(auto x:arr)cout << x << " ";
    cout << "\n";
    
    
    return 0;
}