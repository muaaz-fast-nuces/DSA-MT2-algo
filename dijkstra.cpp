#include <bits/stdc++.h>
using namespace std;

const int V = 6;
int graph[V][V];

void addEdge(int u,int v,int cost){
    graph[u][v] =cost;
    graph[v][u] =cost;
}

void dijkstra(int root){
    bool visited[V] ={false};
    int parent[V] = {0};
    int dis[V] = {0,};
    for (int i = 0; i < V; i++)
    {
        dis[i]  = INT_MAX;
        parent[i]  = i;
    }
    dis[root] =0;
    

    int curr = 0;
    for (int i = 0; i < V; i++)
    {
        int curr= -1;
        int minDis = INT_MAX;
        for (int i = 0; i < V; i++)
        {
            if(!visited[i] && dis[i] < minDis){
                minDis = dis[i];
                curr = i;
            }
        }
        if(curr == -1) break;
        visited[curr] = true;

        for (int i = 0; i < V; i++)
        {   if(!visited[i] && graph[curr][i] ){

            if(dis[i] > dis[curr] + graph[curr][i]){
                dis[i] = dis[curr] + graph[curr][i];
                parent[i]=curr;
            }
        }
        }
        
    }

    
    for (int i = 0; i < V; i++)
    {
        if(dis[i]==INT_MAX){
            cout << "Cost "<< i <<" : UNREACHABLE" <<  "\n" ;
            continue;
        }


        cout << "Cost "<< i <<" : " << dis[i] << "\n" ;

        cout << "Path : " ;
        int par = i;
        while ( par != root)
        {
            cout << par ;
            par = parent[par];
            if(par!=root) cout << " -> "; 
        }
        cout << "\n";
        
    }
    
    
}



int main(){
    addEdge(0, 1, 4);
addEdge(0, 2, 2);
addEdge(1, 2, 1);
addEdge(1, 3, 5);
addEdge(2, 3, 8);
addEdge(2, 4, 10);
addEdge(3, 4, 2);
addEdge(3, 5, 6);
addEdge(4, 5, 3);
dijkstra(0);
}