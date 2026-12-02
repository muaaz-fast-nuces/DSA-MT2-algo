#include <bits/stdc++.h>
using namespace  std;

struct Node{
	int priority;
	int val1,val2;
	Node(int priority,int val1, int val2):priority(priority),val1(val1),val2(val2){}; 
};
const int MAXN = 100;

class MinHeap{
	Node* PQ[MAXN+1] = {nullptr};
	int size=0;
	void percolateUp(){
		int ls =size;
		while(ls>1){
		Node* target = PQ[ls];
		Node* parent = PQ[ls/2];
		if(target->priority < parent->priority){
			Node* pTemp =parent;
			PQ[ls/2] = target;
			PQ[ls] = pTemp;
			ls /= 2;
		}
		else break;
			
		}
	
	}
	void percolateDown(){
		int ls = 1;
		while(ls<size){
		Node* target = PQ[ls];
		Node* c1 = nullptr;Node* c2 = nullptr;
		if(ls*2 <=size){
		c1 = PQ[ls*2];	
		}
		if(ls*2+1 <=size){
		c2 = PQ[ls*2+1];
		}
		if(!c1) break;
		
		if (c1->priority < target->priority && (!c2 || c1->priority <= c2->priority)) {
            PQ[ls] = c1;
            PQ[ls * 2] = target;
            ls *= 2;
        }
		else if(c2 && c2->priority < target->priority){
			Node* temp = target;
			PQ[ls] = c2;
			PQ[ls*2+1] = temp;
			ls = ls*2 + 1;
		}
		else break;
			
		}
	
	}
	public:
		void insert(int priority,int val1, int val2){
			Node* newNode = new Node(priority,val1, val2);	
			if(size >= MAXN){
				cerr << "HEAP is full!";
				return;
			}
			size++;
			PQ[size] = newNode;
			percolateUp();
			
		}
		void pop(){
			if(size == 0){
				cerr << "Nothing to pop!";
				return ;
			}
			Node* toBeDeleted = PQ[1];
			PQ[1]=PQ[size];
			PQ[size] = nullptr;
			size--;
			percolateDown();
			delete toBeDeleted;
			return ;	
		}
		Node* peek(){
			if(!size){
				return nullptr;
			}
			return PQ[1];
		}
		void print(){
			for(int i=1;i<=size;i++){
				cout << PQ[i]->priority << " : " << PQ[i]->val1 << " " << PQ[i]->val2 << "\n";
			}
			
			
		}
		
};

const int V=6;
int Graph[V][V]={0};

void addEdge(int u,int v,int cost,MinHeap& hp){
	Graph[u][v] = cost;
	Graph[v][u] = cost;
	hp.insert(cost,u,v);
}

int findSet(int parent[],int x){
	while (parent[x]!=x)
		x = parent[x];
	return x;
}

void kruskal(MinHeap &hp){
	bool visited[V] = {false};
	int parent[V] = {0};
	for (int i = 0; i < V; i++)
	{
		parent[i] = i;
	}
	int total =0;
	for (int i = 0; i < V-1; i++)
	{
		while (true){
			
			Node* mini = hp.peek();
			if(!mini) break;
			int pr = mini->priority,u=mini->val1 , v=mini->val2; 
			hp.pop();
			if(findSet(parent,u)!=findSet(parent,v)){
				cout << u << "->" << v << " " << pr << "\n";
				total+= pr;
				parent[findSet(parent,parent[u])] = findSet(parent,v);
				break;
			}

		}
	}
	cout << total << "\n";
	
	
	
	
}


int main(){
	MinHeap hp;
	addEdge(0, 1, 4,hp);
	addEdge(0, 2, 2,hp);
	addEdge(1, 2, 1,hp);
	addEdge(1, 3, 5,hp);
	addEdge(2, 3, 8,hp);
	addEdge(2, 4, 10,hp);
	addEdge(3, 4, 2,hp);
	addEdge(3, 5, 6,hp);
	addEdge(4, 5, 3,hp);

	kruskal(hp);


	return 0;
}