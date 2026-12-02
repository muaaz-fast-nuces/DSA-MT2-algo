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
int graph[V][V] = {0};

void addEdge(int u,int v){
    graph[u][v] = 1;
}
void topologicalSort(){
    int deg[V] ={0};
    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            deg[i] += graph[j][i]; 
        }
    }
    
    int queue[2*V] ;
    int front =0,rear=0;
    
    for (int i = 0; i < V; i++)
    {
        if(!deg[i])queue[front++] = i;
    }
    int count = 0;
    while (front > rear)
    {
        int curr = queue[rear++];
        cout << curr << " ";
        count++;
        for (int i = 0; i < V; i++)
        {
            if(!deg[i]) continue;
            deg[i] -= graph[curr][i];
            if(!deg[i]) queue[front++] = i;
        }
        
    }

    if(count != V){
        cout <<"There is a cycle!";
        return;
    }
    
    
    
}

void solve() {
    addEdge(5, 2);
    addEdge(5, 0);
    addEdge(4, 0);
    addEdge(4, 1);
    addEdge(2, 3);
    addEdge(3, 1);
    topologicalSort();
    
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