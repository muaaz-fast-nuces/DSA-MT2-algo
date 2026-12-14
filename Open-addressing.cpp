#include <bits/stdc++.h>
using namespace std;

enum State{empty,occupied,deleted};
class HashMap{
    int size = 7;
    int* values;
    State* hasht;
    int total = 0;
    int hashFunc(int val){
        return ((val%size)+size)%size;
    }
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
        int oldSize = size;
        size = nextPrime(size*2);
        State* newHashT = new State[size]{};
        int* newValues = new int[size]{};
        for(int i=0;i<oldSize;i++){
            insert(values[i],newHashT,newValues);
        }
        delete[] hasht;
        delete[] values;
        hasht = newHashT;
        values = newValues; 
    }
    public:
    HashMap(){
        values = new int[size]{0};
        hasht = new State[size]{};
    }
    void insert(int val,State* st=nullptr,int* values=nullptr){
        if(((float)total/size) > 0.5){
            reHash();
        }
        bool reHashing= st || values;
        if(!values) values = this->values;
        if(!st) st = this->hasht;

        for (int i = 0; i < size; i++)
        {
            int idx = (hashFunc(val)+i*i)%size; 
            if(st[idx]!=occupied){
                st[idx] = occupied;
                values[idx] = val;
                if(!reHashing) total++;
                break;
            }
        }
    }
    bool deleteVal(int val){
        for(int i=0;i<size;i++){
            int idx= (hashFunc(val)+i*i) % size;
            if(hasht[idx]==State::empty){ return false;}
            if(hasht[idx]==occupied && values[idx]==val){
                hasht[idx]=deleted;
                values[idx]= 0;
                total--;
                return true;
            } 
        }
        return false;
    }
    void print(){
        for(int i=0;i<size;i++){
            cout << i << " : " << values[i] << "\n";
        }
    }
};

int main() {
    HashMap st;
    st.insert(9);
    st.insert(16);
    st.insert(30);
    st.insert(23);
    st.insert(2);
    st.insert(3);
    st.insert(10);
    st.insert(17);
    st.insert(17);
    st.print();
    st.deleteVal(17);
    st.deleteVal(17);
    cout << "\n";
    st.print();

    return 0;
}