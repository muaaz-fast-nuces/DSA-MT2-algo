#include <iostream>
using namespace std;

enum State { EMPTY, OCCUPIED, DELETED }; // EMPTY = 0

int sizeTable = 7;
int insertedElems = 0;
State* state = nullptr;
int* keys = nullptr;
int* values = nullptr;

void initTable(int sz) {
    sizeTable = sz;
    insertedElems = 0;
    state = new State[sizeTable];
    keys = new int[sizeTable];
    values = new int[sizeTable];
    for (int i = 0; i < sizeTable; i++) {
        state[i] = EMPTY;
    }
}

bool isPrime(int x) {
    if (x < 2) return false;
    for (int i = 2; i * i <= x; i++) {
        if (x % i == 0) return false;
    }
    return true;
}

int nextPrime(int x) {
    while (!isPrime(x)) x++;
    return x;
}

int hashFunc(int x) {
    return ((x % sizeTable) + sizeTable) % sizeTable;
}

bool insert(int key, int val); // Forward declaration

void rehash() {
    int oldSize = sizeTable;
    State* oldState = state;
    int* oldKeys = keys;
    int* oldValues = values;

    int newSize = nextPrime(oldSize * 2);
    cout << ">> Rehashing: " << oldSize << " -> " << newSize << "\n";
    initTable(newSize); // Global pointers now point to the fresh table

    for (int i = 0; i < oldSize; i++) {
        if (oldState[i] == OCCUPIED) {
            insert(oldKeys[i], oldValues[i]);
        }
    }

    delete[] oldState;
    delete[] oldKeys;
    delete[] oldValues;
}

bool insert(int key, int val) {
    if ((double)insertedElems / sizeTable >= 0.7) {
        rehash();
    }

    int firstDeleted = -1;
    for (int j = 0; j < sizeTable; j++) {
        int idx = (hashFunc(key) + j) % sizeTable;

        if (state[idx] == OCCUPIED && keys[idx] == key) {
            values[idx] = val; // Update existing key without incrementing count
            return true;
        }
        if (state[idx] == DELETED && firstDeleted == -1) {
            firstDeleted = idx; // Remember first reusable tombstoned slot
        }
        if (state[idx] == EMPTY) {
            int target = (firstDeleted != -1) ? firstDeleted : idx;
            keys[target] = key;
            values[target] = val;
            state[target] = OCCUPIED;
            insertedElems++;
            return true;
        }
    }

    // Table had no EMPTY slots, but had a DELETED slot we can reuse
    if (firstDeleted != -1) {
        keys[firstDeleted] = key;
        values[firstDeleted] = val;
        state[firstDeleted] = OCCUPIED;
        insertedElems++;
        return true;
    }
    return false;
}

int search(int key) {
    for (int j = 0; j < sizeTable; j++) {
        int idx = (hashFunc(key) + j) % sizeTable;
        if (state[idx] == EMPTY) return -1;
        if (state[idx] == OCCUPIED && keys[idx] == key) return values[idx];
    }
    return -1;
}

bool remove(int key) {
    for (int j = 0; j < sizeTable; j++) {
        int idx = (hashFunc(key) + j) % sizeTable;
        if (state[idx] == EMPTY) return false;
        if (state[idx] == OCCUPIED && keys[idx] == key) {
            state[idx] = DELETED;
            insertedElems--;
            return true;
        }
    }
    return false;
}

void display() {
    for (int i = 0; i < sizeTable; i++) {
        cout << "[" << i << "] ";
        if (state[i] == OCCUPIED)
            cout << "(" << keys[i] << ", " << values[i] << ")\n";
        else if (state[i] == DELETED)
            cout << "(deleted)\n";
        else
            cout << "-\n";
    }
}

int main() {
    initTable(7);

    insert(101, 85);
    insert(108, 90);
    insert(115, 78);
    insert(102, 88);
    insert(109, 92);

    remove(108);
    cout << "Search 115 after deleting 108: " << search(115) << "\n"; // 78

    insert(122, 95); // Reclaims DELETED slot at index 4
    insert(130, 81); // Triggers rehash 7 -> 17
    display();

    delete[] state;
    delete[] keys;
    delete[] values;
    return 0;
}
