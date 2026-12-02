#include <bits/stdc++.h>
using namespace std;


const int V = 6;

int graph[V][V] ={0};

void addEdge(int u,int v,int cost){
	graph[u][v] = cost;
	graph[v][u] = cost;
}

void MST(int root = 0 ) {
	bool visited[V] = {false};
	visited[root] =true;
	int ans[V]={0};
	
	for(int k=0;k<V-1;k++){
		int lowest = INT_MAX;
		int node = 0;
		int parent = 0;
		for(int i=0;i<V;i++){
			if(!visited[i]) continue;
			for(int j=0;j<V;j++){
				if(!visited[j]&&graph[i][j]){
					if(lowest > graph[i][j]){
						lowest = graph[i][j];
						node = j;
						parent = i;
					}
				}
			}
		}
		visited[node] = true;
		ans[node] = parent;
	}
	int total =0;
	for(int i=0;i<V;i++){
		if(i==root) continue;
		cout << ans[i] << "-" << i << " " << graph[i][ans[i]] << "\n";
		total+= graph[i][ans[i]];
	}
	cout << total << "\n";
	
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
	MST(0);
	return 0;
}
