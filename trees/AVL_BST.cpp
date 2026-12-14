#include<iostream>
#include<queue>
using namespace std;

template <class T>
class Node{
public:
    T data;
    Node<T> *left;
    Node<T> *right;
    int height;
   Node() {
    data = T();
    left = right = nullptr;
    height = 1;
}
    Node(T v){
        data = v;
        left =0;
        right =0;
        height = 1;
    }
};

template<class T>
class AVL{
Node<T>*root;
int countNodesHelper(Node<T>* node) {
    if (node == nullptr) {
        return 0;
    } 
    return 1 + countNodesHelper(node->left) + countNodesHelper(node->right);
}
void balancedtreeH(int*arr, int start, int end){
	if(start>end)
	 return ;
	int mid = start + (start - end)/2;
	insert(arr[mid]);
	balancedtreeH(arr,start,mid-1);
	balancedtreeH(arr,mid+1,end);
}

Node<T>* construct(vector<int> inorder,vector<int>preorder, int instart,int inend, int &preindex){
	if(instart>inend || preindex>=preorder.size()) {
		return nullptr ;
	}
	int rootvalue = preorder[preindex++];
	Node<T>* n = new Node<T>(rootvalue);
	int mid = instart;
	while(mid<=inend && inorder[mid]!= rootvalue){
		mid++;
	}
	n->left = construct(inorder,preorder,instart,mid-1,preindex);
	n->right = construct(inorder,preorder,mid+1,inend,preindex);	
	return n;
}
//right rotation
Node<T>* rightrotation(Node<T>*t){
    Node<T> *T_left = t->left;
    t->left = T_left->right;
    T_left ->right = t;
    updateHeight(t);
    updateHeight(T_left);
    return T_left;
}
//left roation
Node<T>* leftrotation(Node<T>*t){
    Node<T>* T_right = t->right;
    t->right = T_right->left;
    T_right->left = t;
    updateHeight(t);
     updateHeight(T_right);
    return T_right;
}
bool isBSTHelper(Node<T>* node, Node<T>*& prev) const {
    if (node == nullptr) return true;

    if (!isBSTHelper(node->left, prev)) return false;

    if (prev != nullptr && node->data <= prev->data) return false;
    prev = node;

    return isBSTHelper(node->right, prev);
}

bool isBST(Node<T>* node) const {
    Node<T>* prev = nullptr;
    return isBSTHelper(node, prev);
}

bool checkBalanceAllNodes(Node<T>* node) {
        if (node == nullptr) {
            return true;
        }
        int bf = getBalanceFactor(node);
        if (bf < -1 || bf > 1) {
            return false;
        }
        return checkBalanceAllNodes(node->left) &&
               checkBalanceAllNodes(node->right);
    }
//helper function for pre order
void preorderH(Node<T>* node) const {
        if (node == nullptr) return;
        cout << node->data << " ";
        preorderH(node->left);
        preorderH(node->right);
    }
//helper funtion for post order
void postorderH(Node<T>* node) const {
        if (node == nullptr) return;
        postorderH(node->left);
        postorderH(node->right);
        cout << node->data << " ";
    }
//helper funtion fo inorder
void inorderH(Node<T>* node) const {
        if (node == nullptr) return;
        inorderH(node->left);
        cout << node->data << " ";
        inorderH(node->right);
    }
Node<T>* getParentNode(Node<T>* node, Node<T>* target) const {
    if (node == nullptr || node == target) return nullptr;
    if (node->left == target || node->right == target) return node;
    if (target->data < node->data) return getParentNode(node->left, target);
    return getParentNode(node->right, target);
}
//height
int getHeight(Node<T>* n) {
    if (!n) {
        return 0;
    }
    return n->height;
}
//balance factor
int getBalanceFactor(Node<T>* t) {
    if (!t) {
        return 0;
    }
    return getHeight(t->left) - getHeight(t->right);
}
//update height
void updateHeight(Node<T>* n) {
    if (n) {
        int leftH = getHeight(n->left);
        int rightH = getHeight(n->right);
        n->height = (leftH > rightH ? leftH : rightH) + 1;
    }
}
//remove a specifuc node
Node<T>*removeH(Node<T>*r , T v){
    if(r == nullptr){
        return r;

    }
    if(r->data >v){
        r->left = removeH(r->left, v);
    }
    else if(r->data <v){
        r->right = removeH(r->right, v);
    }
    else
    {
        // No child
        if (r->left == nullptr && r->right == nullptr)
        {
            delete r;
            return nullptr;
        }
        else if (r->left == nullptr)
        {
            Node<T>* temp = r->right;
            delete r;
            return temp;
        }
        else if (r->right == nullptr)
        {
            Node<T>* temp = r->left;
            delete r;
            return temp;
        }
        // 2 Children 
        else
        {
            Node<T>* temp = minimum_node(r->right);
            r->data = temp->data;
            r->right = removeH(r->right, temp->data);
        }
    
}
if (r == nullptr)
    return nullptr;
updateHeight(r);
return rebalance(r);
}

Node<T>* minimum_node(Node<T>* node) {
        Node<T>* curr = node;
        while (curr && curr->left != nullptr) {
            curr = curr->left;
        }
        return curr;
    }
//insert
Node<T>* insertH(Node<T>* node, T v) {
        if (node == nullptr)
          return new Node<T>(v);

        if (v < node->data) {
            node->left = insertH(node->left, v);
        } else if (v > node->data) {
            node->right = insertH(node->right, v);
        } else {
            return node; 
        }

        updateHeight(node);
        return rebalance(node);
    }
public:

AVL() {
        root = nullptr;
    }

~AVL() {
        destroy(root);
        root = nullptr;
    }
AVL(const AVL& other) {
    root = copyTree(other.root);
}

AVL& operator=(const AVL& other) {
    if (this != &other) {
        destroy(root);
        root = copyTree(other.root);
    }
    return *this;
}

//rebalance for delete
Node<T>* rebalance(Node<T>*r){
    int bf = getBalanceFactor(r);
    if(bf>1){
        int lbf = getBalanceFactor(r->left);
        if(lbf<0){
            r->left = leftrotation(r->left);
            
        }
       return rightrotation(r);
    }
    if(bf<-1){
        int rbf = getBalanceFactor(r->right);
        if(rbf>0){
            r->right = rightrotation(r->right);
             
        }
        return leftrotation(r);
    }
    return r;
}

void preOrder() const {
        cout << "PreOrder: ";
        preorderH(root);
        cout << endl;
}

// postOrder
void postOrder() const {
        cout << "PostOrder: ";
        postorderH(root);
        cout << endl;
}

// inOrder
void inOrder() const {
        cout << "InOrder: ";
        inorderH(root);
        cout << endl;
}

// levelOrder
void levelOrder() const {
        cout << "LevelOrder: ";
        if (root == nullptr) {
            cout << endl;
            return;
        }
        queue<Node<T>*> q;
        q.push(root);
        while (!q.empty()) {
            Node<T>* curr = q.front();
            q.pop();
            cout << curr->data << " ";
            if (curr->left)
              q.push(curr->left);
            if (curr->right) q.push(curr->right);
        }
        cout << endl;
}


void insert(T v) {
        root = insertH(root, v);
    }

void remove(T v) {
        root = removeH(root, v);
    }
Node<T>* copyTree(Node<T>* n) {
        if (!n) return nullptr;
        Node<T>* c = new Node<T>(n->data);
         c->height = n->height;
        c->left = copyTree(n->left);
        c->right = copyTree(n->right);
        return c;
}
//is avl or not
bool isAVL(Node<T>* node) {
        if (node == nullptr) {
            return true;
        }
        return isBST(node) && checkBalanceAllNodes(node);
    }
bool isAVL() {
        return isAVL(root);
    }

T getParent(T nodeVal) const {
        Node<T>* target = findNode(root, nodeVal);
        if (target == nullptr || target == root) {
            cout << "Parent does not exist!" << endl;
            return T();
        }
        Node<T>* pNode = getParentNode(root, target);
        return (pNode != nullptr) ? pNode->data : T();
    }

void construct_from_traversals(vector<int> in_order, vector<int> pre_order){
	int preindex =0;
	int s = sizeof(in_order);
	root =  construct(in_order,pre_order,0,s-1,preindex);
}
int countNodes() const {
    return countNodesHelper(root);
}
Node<T>* findNode(Node<T>* node, T val) const {
        if (node == nullptr) return nullptr;
        if (val == node->data) return node;
        if (val < node->data) return findNode(node->left, val);
        return findNode(node->right, val);
    }

void destroy(Node<T>* node) {
        if (node == nullptr) 
         return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
void createBalancedtree(int*arr, int start, int end){
	if(root!=nullptr){
	 destroy(root);
	 root = nullptr;
}
	  balancedtreeH(arr, start,end);
	
}
void createbackbone(root){
	Node<T>*temp = root;
	while(temp!=0){
		if(temp->right == nullptr){
		root = rightrotation(temp->left);
		temp = temp->left;
		}
	else{
		temp = temp->right;
	}	
	}
}
void createperfecttree(){
	
}
};
int main(){
AVL<int> bst;
int arr[] = {0,1,2,3,4,5,6,7,8,9};
int n = sizeof(arr)/sizeof(arr[0]);
bst.createBalancedtree(arr,0,n-1);
//vector<int> in1 = {1, 2, 3, 4, 5, 6};
//vector<int> pre1 = {3, 1, 2, 5, 4, 6};
//bst.construct_from_traversals(in1, pre1);
bst.levelOrder();
//bst.preOrder();
//bst.postOrder();
//AVL<int> tree;
    // tree.insert(30);
    // tree.insert(20);
    // tree.insert(40);
    // tree.insert(10);
    // tree.insert(25);
    // tree.insert(5);
    // tree.remove(30);
    //tree.remove(10);
    //tree.remove(25);
    //tree.inOrder();
//   tree.insert(50);
//    tree.insert(75);
//    tree.insert(65);
//    tree.insert(85);
//    tree.insert(80);
//    tree.insert(25);
//    tree.insert(60);
//    tree.insert(55);
//    tree.insert(90);
//    tree.insert(88);
//    tree.insert(100);
//    tree.remove(88);
//    cout << "Is AVL: " << (tree.isAVL() ? "Yes" : "No") << endl;
//    tree.levelOrder();
}
// Node<T>* do_roations(Node<T>*t){
//     if (!t) {
//         return nullptr;
//     }
//     int bf = getBalanceFactor(t);
// if (bf > 1) {
//         if (getBalanceFactor(t->left) < 0) {
//             t->left = leftrotation(t->left);
//         }
//         return rightrotation(t);
//     }

// if (bf < -1) {
//         if (getBalanceFactor(t->right) > 0) {
//             t->right = rightrotation(t->right);
//         }
//         return leftrotation(t);
//     }

//     return t;
// }
