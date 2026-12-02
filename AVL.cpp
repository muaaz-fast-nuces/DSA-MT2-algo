#include <iostream>
using namespace std;
struct Node{
    int val;
    Node* left;
    Node* right;
    int h;
    Node( int val,Node* left=nullptr, Node* right= nullptr, int h=0):val(val),left(left),right(right),h(h){}

};

class AVL{
    Node* root = nullptr;
    Node* insert(Node* root,int v){
        if(!root) return new Node(v);
        if(v > root->val){
            root->right = insert(root->right,v);
            root = fixRight(root);
        }
        else {
            root->left = insert(root->left,v);
            root = fixLeft(root);
        }
        return root;
    }
    Node* inOrderSuccessor(Node* root){
        Node* temp = root;
        while(temp->left){
            temp= temp->left;
        }
        return temp;
    }
    Node* pop(Node* root,int v){
        if(!root) return nullptr ;
        if(v > root->val){
            root->right = pop(root->right,v);
            root = fixLeft(root);
        }
        else if(v<root->val) {
            root->left = pop(root->left,v);
            root = fixRight(root);
        }
        else{
            if(!root->left && !root->right){
                delete root;
                return nullptr;
            }
            if(!root->right){
                Node* L = root->left;
                delete root;
                return L;
            }
            if(!root->left){
                Node* R = root->right;
                delete root;
                return R;
            }
            Node* IOS = inOrderSuccessor(root->right);
            root->val = IOS->val;
            root->right = pop(root->right,IOS->val);
            root = fixLeft(root);
        }

        return root;
    }
    int getHeight(Node* root){
        return root ? root->h : -1;
    }
    void fixHeight(Node* root){
        root->h = max(getHeight(root->left),getHeight(root->right))+1;
    }
    Node* LeftRotate(Node* root){
        Node * R = root->right;
        root->right = R->left;
        R->left = root;
        fixHeight(root);
        fixHeight(R);
        return R;
    }
    Node* RightRotate(Node* root){
        Node * L = root->left;
        root->left = L->right;
        L->right= root;
        fixHeight(root);
        fixHeight(L);
        return L;
    }
    Node* fixRight(Node* root){
        if( (getHeight(root->right) - getHeight(root->left)) >=2){
            if(getHeight(root->right->right) >= getHeight(root->right->left)){
                root = LeftRotate(root);

            }
            else{
                root->right= RightRotate(root->right);
                root = LeftRotate(root);
            }
        }
        else{
            fixHeight(root);
        } 
        return root; 
    }
    Node* fixLeft(Node* root){
        if( (getHeight(root->left) - getHeight(root->right)) >=2){
            if(getHeight(root->left->left) >= getHeight(root->left->right)){
                root = RightRotate(root);

            }
            else{
                root->left = LeftRotate(root->left);
                root = RightRotate(root);
            }
        }
        else{
            fixHeight(root);
        } 
        return root; 
    }
    void print(Node* root){
        if(!root)return;
        print(root->left);
        cout << root->val << " ";
        print(root->right);
    }

    public:
        void insert(int v){
            root= insert(root,v);
        }
        void pop(int v){
            root= pop(root,v);
        }
        void print(){
            print(root);
            cout << "\n";
        }

};

int main(){
    AVL avl;
    avl.insert(10);
    avl.insert(7);
    avl.insert(11);
    avl.insert(12);
    avl.insert(13);
    avl.pop(13);
    avl.insert(14);
    avl.insert(15);
    avl.insert(16);
    avl.print();
    return 0;
}
