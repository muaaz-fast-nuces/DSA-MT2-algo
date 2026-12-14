#include <iostream>
using namespace std;
struct Node{
    int key;
    Node* next= nullptr;
    Node(int key,Node* next=nullptr):key(key),next(next){} 
};

const int SIZE = 7;
class Myset{
    Node** hashTable= new Node*[SIZE]{}; 
    int size = 0;
    int currMax= SIZE;
    int nextPrime(int x){
        while(true){
            bool found = true;
            for (int i = 2; i*i <= x; i++)
            {
                if(x%i ==0) {found= false;break;}
            }
            if(found) return x;
            x++;            
        }
    }
    void reHash(){
        int oldMax= currMax;
        currMax= nextPrime(currMax*2);
        Node** newTable = new Node*[currMax]{};
        for(int i=0;i<oldMax;i++){
            Node* t = hashTable[i];
            while(t){
                Node* nxt = t->next;
                insert(t->key,newTable);
                delete t;
                t = nxt;
            }
        }
        delete[] hashTable;
        hashTable = newTable;
    }
    public:
    int hashFunc(int key){
        return ((key%currMax) + currMax) % currMax;
    }
    void insert(int key,Node** ht=nullptr){
    if(!ht)size++;
    if(!ht) ht=hashTable;
        // sorted linked list
    if(getLoadFactor() > 0.7){
            reHash();
            ht = hashTable;
    }
    Node* t = ht[hashFunc(key)];
    Node* newNode = new Node(key);
    if(!t){ ht[hashFunc(key)] = newNode;return;}

    while(t->next){
        if(t->next->key >= key) break;
        t=t->next;
    }
    if(t->key > key) { ht[hashFunc(key)] = newNode;newNode->next = t;}
    else {
        Node* NextNode = nullptr;
        if(t->next) NextNode= t->next;

        t->next = newNode;
        newNode->next = NextNode;
    }
}
void printHashTable(){
    for (int i = 0; i < currMax; i++)
    {   cout << i << " : ";
        Node* t= hashTable[i];
        while(t){
            cout << t->key << " "; 
            t= t->next;
        }
        cout << endl;
    }
    
}
float getLoadFactor(){
    return (float)size/currMax;
}
};

int main(){
    Myset st;
    st.insert(9);
    st.insert(16);
    st.insert(30);
    st.insert(23);
    st.insert(2);
    st.insert(3);
    st.insert(7+3);
    st.insert(14+3);
    st.printHashTable();
    cout << st.getLoadFactor() << "\n";
}