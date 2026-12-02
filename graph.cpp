#include <bits/stdc++.h>
using namespace std;

/* --- TYPEDEFS & MACROS --- */
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;

#define pb push_back
#define eb emplace_back
#define all(x) (x).begin(), (x).end()
#define sz(x) static_cast<int>((x).size())
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define rrep(i, a, b) for (int i = (a); i >= (b); --i)

/* --- CONSTANTS --- */
const int INF = 1e9 + 7;
const ll LINF = 1e18 + 9;
const int MOD = 1e9 + 7; // 998244353
const int V = 6;

struct Node{
    int data;
    Node* next;
    Node( int data, Node* next=nullptr):data(data),next(next){}
};
Node* graph[V] ={nullptr};

void addEdgeUnDirected(int u,int v){
    Node* temp = graph[u];
    Node* newNode = new Node(v,temp);
    graph[u]= newNode;

    temp = graph[v];
    newNode = new Node(u,temp);
    graph[v]= newNode;
    
}

void insert(int val, Node* Vertex){
    Node* newNode= new Node(val,Vertex);
    Vertex = newNode;
    return;
}
bool visited[V] = {0};

void dfs(int idx){
    if(!graph[idx]) return;
    cout << idx << " ";
    
    visited[idx] = true;
    Node* temp = graph[idx];
    while (temp)
    {   
        if(!visited[temp->data]){
            dfs(temp->data);
        }
        temp = temp->next;
    }
    
}
void listFormatPrint(){

    for (int i = 0; i < V; i++)
    {
        cout << i << " : ";
        Node* temp = graph[i];
        while (temp)
        {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << "\n";
        
    }
    
}

void bfs(){
 
    
    int queue[2*V];
    int front =0, rear =0;
    queue[front++] = 0;
    visited[0] = true;

    while (rear < front)
    {
        int idx = queue[rear++];
        Node* root = graph[idx];
        cout << idx<< " ";
        while (root)
        {
            if(!visited[root->data]){
                visited[root->data] = true;
                queue[front++] = root->data;
            }
            root = root->next;
        }
        
    }
    cout << "\n";

    
}
void solve() {
addEdgeUnDirected(0, 1);
addEdgeUnDirected(0, 2);
addEdgeUnDirected(1, 3);
addEdgeUnDirected(1, 4);
addEdgeUnDirected(2, 4);
addEdgeUnDirected(3, 5);
addEdgeUnDirected(4, 5);

listFormatPrint();
   for (int i = 0; i < V; i++)
    {
        visited[i] = false;
    }
dfs(0);

}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t = 1;
    // cin >> t; 
    while (t--) {
        solve();
    }

    return 0;
}