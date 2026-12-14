#include <iostream>
#include <cassert>
#include <climits>
#include <algorithm>
using namespace std;

const int MAXN = 20;

class MinHeap
{
    int heap[MAXN];
    int size = 0;

    void heapifyDown(int i)
    {
        while (true)
        {
            int l = 2 * i + 1, r = l + 1;
            int smallest = i;

            if (l < size && heap[l] < heap[smallest]) smallest = l;
            if (r < size && heap[r] < heap[smallest]) smallest = r;

            if (smallest == i) break;
            swap(heap[smallest], heap[i]);
            i = smallest;     
        }
    }

    void heapifyUp(int i)
    {
        while (i > 0)
        {
            int parent = (i - 1) / 2;
            if (heap[parent] <= heap[i]) break;
            swap(heap[parent], heap[i]);
            i = parent;
        }
    }

    void bottomUp()
    {
        for (int i = size / 2 - 1; i >= 0; i--)
            heapifyDown(i);
    }

public:
    MinHeap(int arr[], int n)
    {
        assert(n >= 0 && n <= MAXN);
        size = n;
        for (int i = 0; i < n; i++) heap[i] = arr[i];
        bottomUp();
    }

    void insert(int val)
    {
        if (size >= MAXN) { cerr << "Heap is full\n"; return; }
        heap[size] = val;
        heapifyUp(size);
        size++;
    }

    // Standard in-place heap sort on heap[0 .. size-1].
    // The heap is consumed; afterwards heap[0 .. n-1] holds the result.
    void heapSort(bool ascending = true)
    {
        int n = size;
        for (int end = n - 1; end > 0; end--)
        {
            swap(heap[0], heap[end]);   // move current min to the tail
            size--;                     // shrink the heap
            heapifyDown(0);
        }
        size = n;
        if (ascending)
            reverse(heap, heap + n);    // min-heap extraction gives descending order
    }

    void preOrder(int i = 0) const
    {
        if (i >= size) return;
        cout << heap[i] << ' ';
        preOrder(2 * i + 1);
        preOrder(2 * i + 2);
    }

    int top() const { return size ? heap[0] : INT_MAX; }


    int popMin()
    {
        if (!size) { cerr << "Heap is empty\n"; return INT_MAX; }
        int temp = heap[0];
        heap[0] = heap[size - 1];
        size--;
        if (size > 0) heapifyDown(0);
        return temp;
    }

    bool empty() const { return size == 0; }
    int getSize() const { return size; }

    friend ostream &operator<<(ostream &os, const MinHeap &h)
    {
        for (int i = 0; i < h.size; i++) os << h.heap[i] << ' ';
        return os;
    }
};

int main()
{
    int arr[] = {9, 78, 6, 5, 4, 4, 33, 4, 32, 356, 456, 3456};
    int n = sizeof(arr) / sizeof(arr[0]);

    MinHeap mh(arr, n);
    cout << "pre-order of heap: " << mh << "\n";

    mh.heapSort(true);
    cout << "ascending:  " << mh << "\n";

    MinHeap mh2(arr, n);
    mh2.heapSort(false);
    cout << "descending: " << mh2 << "\n";

    MinHeap mh3(arr, n);
    mh3.insert(1);         
    cout << "min after insert(1): " << mh3.top() << "\n";
    cout << "popMin: " << mh3.popMin() << ", new min: " << mh3.top() << "\n";
    return 0;
}