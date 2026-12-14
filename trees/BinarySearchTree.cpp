#include<iostream>
using namespace std;

template <class T>
class Node{
public:
    T data;
    Node<T> *left;
    Node<T> *right;
    Node(){
        left = right = nullptr;
       
    }
    Node(T v){
        data = v;
        left =0;
        right =0;
    }
   

};

template <class T>
class BST{
    private:
     Node<T>*root;
T countNodesHelper(Node<T>* node) {
    if (node == nullptr) {
        return 0;
    } 
}
Node<T>*kthLargestHelper(Node<T>* node, T k, int& count) const {
    if (node == nullptr) {
        return nullptr;
    }
     Node<T>* rightRes = kthLargestHelper(node->right, k, count);
    if (rightRes != nullptr) {
        return rightRes;
    }
     count++;
    if (count == k) {
        return node;
    }
  return kthLargestHelper(node->left, k, count);
}
T getHeight(Node<T>* node)
{
    if (node == nullptr)
        return -1;

    int leftH  = getHeight(node->left);
    int rightH = getHeight(node->right);

    return 1 + max(leftH, rightH);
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
//find node
Node<T> *findNode(Node<T> *r, T v){
    if(!r){
        return nullptr;
    }
    if(r->data == v){
        return r;
    }
    Node<T> *l =findNode(r->left,v);
    if(l){
        return l;
    } 
    return findNode(r->right,v);
}
//parent node get helper

Node<T>* getParentNode(Node<T>* curr, Node<T>* target) const {
        if (curr == nullptr || curr == target) 
         return nullptr;
        if (curr->left == target || curr->right == target)
          return curr;
        
        Node<T>* leftResult = getParentNode(curr->left, target);
        if (leftResult != nullptr) 
         return leftResult;
        
        return getParentNode(curr->right, target);
}
public:
//insert node
void insert(T key){
        if(!root)
         root = new Node<T>key;
        Node<T>*curr = root;
        Node<T>*p;
        while(curr!= nullptr){
            if(curr->info>key){
                p = curr;
                curr = curr->left;
            }
            else{
                p = curr;
                curr = curr->right;
            }
            if(p->info>key){
                p->left = new Node<T> key;
            }
            else{
                 p->right = new Node<T> key;
            }
        }
    }
void setRoot(T v) {
        if (root == nullptr) {
            root = new Node<T>(v);
        } else {
            root->data = v;
        }
    }
T getRoot() const {
        if (isEmpty()) {
            cout << "Tree is empty!" << endl;
            return T();
        }
        return root->data;
    }
void setLeftChild(T parentVal, T childVal) {
        Node<T>* pNode = findNode(root, parentVal);
        if (pNode == nullptr) {
            cout << "Parent not found " << endl;
            return;
        }
        if (pNode->left == nullptr) {
            pNode->left = new Node<T>(childVal);
        } else {
            pNode->left->data = childVal;
        }
    }
void setRightChild(T parentVal, T childVal) {
        Node<T>* pNode = findNode(root, parentVal);
        if (pNode == nullptr) {
            cout << "Parent not found!" << endl;
            return;
        }
        if (pNode->right == nullptr) {
            pNode->right = new Node<T>(childVal);
        } else {
            pNode->right->data = childVal;
        }
    }
//getLeftChild
T getLeftChild(T parentVal) const {
        Node<T>* pNode = findNode(root, parentVal);
        if (pNode != nullptr && pNode->left != nullptr) {
            return pNode->left->data;
        }
        cout << "Left child does not exist!" << endl;
        return T();
    }

//  getRightChild
    T getRightChild(T parentVal) const {
        Node<T>* pNode = findNode(root, parentVal);
        if (pNode != nullptr && pNode->right != nullptr) {
            return pNode->right->data;
        }
        cout << "Right child does not exist!" << endl;
        return T();
    }
//search from key
Node<T>* searchkey(T key){
    if(!root){
        return;
    }
    Node<T>* curr = root;
    while(curr != nullptr){
        if(curr->info == key){
            return curr;
        }
        if(curr->info > key){
            curr = curr->left;
        }
        else{
            curr = curr->right;
        }

    }
    return curr;
    
}
//minimum node
Node<T>* minimum_node(){
    if(!root){
        return root;
    }
    Node<T> *curr = root;
    while(curr->left != nullptr){
        curr = curr->left;
    }
    return curr;
}
//maximum node
Node<T>* maximum_node(){
    if(!root){
        return root;
    }
    Node<T> *curr = root;
    while(curr->right != nullptr){
        curr = curr->right;
    }
    return curr;
}
//delete node
~BST(){
    Node<T> *v = root;
    delH(v);
}

void delH(Node<T> *r){
    if(!r)
     return;
    delH(r->left);
    delH(r->right);
    delete r;
}
//remove a specific node
void remove(T key){
    if(root == nullptr)
     return;
    Node<T>* curr = root;
    Node<T>*p;
        while(curr!= nullptr && curr->data != key){
            p = curr;
            if(curr->info>key){
             curr = curr->left;
            }
            else{
                curr = curr->right;
            }
            if (curr == nullptr) {
        cout << "Node not found!" << endl;
        return;
    }
    if (curr->left == nullptr && curr->right == nullptr) {
        if (p == nullptr) {
            root = nullptr; 
        } 
        else if (p->left == curr) {
            p->left = nullptr;
        } 
        else {
            p->right = nullptr;
        }
        delete curr;
    }
            if(curr->left && !curr->right || !curr->left && curr->right){
              Node<T> * Parent = getParent(key);
              if(!curr->left && curr->right){
                parent->right = curr->right;
                delete curr;
              }
              if(curr->left && !curr->right){
                parent->left = curr->left;
                delete curr;
              } 
            }
}
}

//parent node
T getParent(T nodeVal) const {
        Node<T>* target = findNode(root, nodeVal);
        if (target == nullptr || target == root) {
            cout << "Parent does not exist!" << endl;
            return T();
        }
        Node<T>* pNode = getParentNode(root, target);
        return (pNode != nullptr) ? pNode->data : T();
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


//remove a specifuc node
Node<T>*remove(Node<T>*r , T v){
    if(r == nullptr){
        return r;

    }
    if(r->data >v){
        r->left = remove(r->left, v);
    }
    else if(r->data <v){
        r->right = remove(r->right, v);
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
            r->right = remove(r->right, temp->data);
        }
    return r;
}
}
//get height
T getHeight()
{
    return getHeight(root);
}
//succesor
Node<T>* successor(Node<T>* root, T target) {
    Node* succ = NULL;
    Node* curr = root;
    while (curr) {
        if (target < curr->data) {
            succ = curr;        
            curr = curr->left;
        } else if (target > curr->data) {
            curr = curr->right;
        } else {
            if (curr->right) {    // Case 1
                Node* t = curr->right;
                while (t->left){
                 t = t->left;
                return t;}
            }
            break;               
        }
    }
    return succ;
}
//decessor

//print sub tree
void printSubtree(Node<T>* root) {
    if (!root) return;
    cout << root->data << " ";
    printSubtree(root->left);
    printSubtree(root->right);
}
//desendant
void printDescendants(Node<T>* root, T target) {
    Node* t = findNode(root, target);
    if (!t) return;
    printSubtree(t->left);
    printSubtree(t->right);
}
//ancestors
void printAncestorsBST(Node<T>* root, T target) {
    Node* curr = root;
    while (curr && curr->data != target) {
        cout << curr->data << " ";
        if (target < curr->data) curr = curr->left;
        else curr = curr->right;
    }
}
Node<T>* rotL(Node<T>* x) {
        Node<T>* y = x->right;
        x->right = y->left;
        y->left = x;
        return y;
    }

Node<T>* rotR(Node<T>* x) {
        Node<T>* y = x->left;
        x->left = y->right;
        y->right = x;
        return y;
    }
 Node<T>* copyTree(Node<T>* n) {
        if (!n) return nullptr;
        Node* c = new Node(n->data);
        c->left = copyTree(n->left);
        c->right = copyTree(n->right);
        return c;
}
Node<T>* kthSmallestByDecrement(Node<T>*node, int& k) {
    if (node == nullptr) {
        return nullptr;
    }
    Node<T>* leftRes = kthSmallestByDecrement(node->left, k);
    if (leftRes != nullptr) {
        return leftRes;
    }

    k--;
    if (k == 0) {
        return node;
    }

    return kthSmallestByDecrement(node->right, k);
}


T countNodes() const {
    return countNodesHelper(root);
}

void printKthLargest(T k) const {
    if (root == nullptr || k <= 0) {
        cout << "Invalid k or BST is empty" << endl;
        return;
    }

    int count = 0;
    Node<T>* ans = kthLargestHelper(root, k, count);

    if (ans != nullptr) {
        cout << k << "-th largest node: " << ans->data << endl;
    } else {
        cout << "BST has fewer than " << k << " nodes." << endl;
    }
}















};

int main(){
    BST<int> tree;
    
    tree.setRoot(50);
    tree.setLeftChild(50, 30);
    tree.setRightChild(50, 70);
    tree.setLeftChild(30, 20);
    tree.setRightChild(30, 40);
    tree.setLeftChild(70, 60);
    tree.setRightChild(70, 80);
    tree.inOrder(); 
    tree.levelOrder();
}