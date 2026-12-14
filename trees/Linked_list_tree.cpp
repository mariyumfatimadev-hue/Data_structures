#include <iostream>
#include <cmath>
#include <queue>
#include<stack>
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
template<class T>
class Binarytree{
private:
	Node<T> *root;
int widthoftreeH(Node<int> *r) {

 if(!r)
    return 0;
queue<Node<T>*>q;
q.push(r);
int width =0;
while(!q.empty())
{
	int n= q.size();
	if(n>width){
		width = n;
	}
	for(int i =0; i< n; i++){
		Node<T> *curr = q.front();
		q.pop();
		if(curr->left){
				q.push(curr->left);
        }
	     if(curr->right){
				q.push(curr->right);
	   }				
   }
}
	return width;
	 	
}
 //count in range helper
int inrangeH(T a , T b){
	Node<int> *r = root;
	if(r == nullptr){
	return 0;
	}
    int count =0;
    queue<Node<T>*> q;
	q.push(root);
	while(!q.empty()){
	Node<T> *curr = q.front();
	q.pop();
	if(curr->data >=a && curr->data <=b){
		count++;
		
	}

	if(curr->left){
		q.push(curr->left);
	}
    if(curr->right){
    	q.push(curr->right);
	}	
	}
return count;
}
//isbinaryhelper
bool isbinaryfullH(Node<T> *r){
if(r == nullptr) return true;
    if(r->left == nullptr && r->right == nullptr) return true;
    if(r->left != nullptr && r->right != nullptr) {
        return isbinaryfullH(r->left) && isbinaryfullH(r->right);
    }
    return false;

}
//find max helper
int findmaxH(Node<T> *r){
	if(!r) return T();
    T maxvalue = r->data;
    queue<Node<T>*> q;
	q.push(r);
	while(!q.empty()){
	Node<T> *curr = q.front();
	q.pop();
	if(curr->data > maxvalue){
		maxvalue = curr->data;
	
	}
	
	if(curr->left){
		q.push(curr->left);
	}
    if(curr->right){
    	q.push(curr->right);
	}
		
}
	return maxvalue;
}
//find min
int findminH(Node<T>*r){
	
	if(!r ){
	return T();
	}
    T minvalue = r->data;
    queue<Node<T>*> q;
	 q.push(r);
	while(!q.empty()){
	Node<T> *curr = q.front();
	q.pop();
	if(curr->data < minvalue){
		minvalue = curr->data;
		
	}
	if(curr->left){
		q.push(curr->left);
	}
    if(curr->right){
    	q.push(curr->right);
	}
	return minvalue;	
	}
}
//is complete 
bool iscompleteH(Node<T>*r){
if (r == nullptr) return true;
    queue<Node<T>*> q;
    q.push(r);
    bool nullNodeEncountered = false;
    
    while(!q.empty()){
        Node<T>* curr = q.front();
        q.pop();
        
        if(curr == nullptr){
            nullNodeEncountered = true;
        } else {
            if(nullNodeEncountered) return false;
            q.push(curr->left);
            q.push(curr->right);
        }
    }
    return true;	
}
//get height
int getHeight(Node<T>* node) const {
        if (node == nullptr) return 0;
        int leftHeight = getHeight(node->left);
        int rightHeight = getHeight(node->right);
        return 1 + max(leftHeight, rightHeight);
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
//parenthesized view helper
void displayParenthesizedviewH(Node<T> *r){
    if(r == nullptr)
     return;
    cout<<r->data;
    if(r->right || r->left){
        cout<<"( ";
    }
    displayParenthesizedviewH(r->left);
    if(r->right){
        cout<< ",";
    }
    displayParenthesizedviewH(r->right);
    if(r->left || r-> right){
        cout<<")";
    }

}
//internal nodes helper
int countInternalNodesH(Node<T>* node) const {
    if (node == nullptr)
      return 0;
    if (node->left == nullptr && node->right == nullptr) {
        return 0;
    }
    return 1 + countInternalNodesH(node->left) + countInternalNodesH(node->right);
}
//external nodes helper
int countExternalNodesH(Node<T>* node) const {
    if (node == nullptr)
      return 0;
    if (node->left == nullptr && node->right == nullptr) {
        return 1;
    }
    return countExternalNodesH(node->left) + countExternalNodesH(node->right);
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
//delete tree
void removetree(Node<T>* node) {
        if (node == nullptr) return;
       removetree(node->left);
       removetree(node->right);
        delete node;
    }
//count all nodes in a tree
int countnodesH(Node<T>* node) const {
        if (node == nullptr) return 0;
        return 1 + countnodesH(node->left) + countnodesH(node->right);
    }
//count leaves nodes ina tree
int countLeavesH(Node<T>* node) const {
        if (node == nullptr) return 0;
        if (node->left == nullptr && node->right == nullptr) return 1;
        return countLeavesH(node->left) + countLeavesH(node->right);
    }
//nodes with one child
int countnodes_oneChildH(Node<T>* node) const {
        if (node == nullptr) return 0;
        int count = 0;
        if ((node->left != nullptr && node->right == nullptr) || (node->left == nullptr && node->right != nullptr)) {
            count = 1;
        }
        return count + countnodes_oneChildH(node->left) + countnodes_oneChildH(node->right);
    }
//find level of a node
int findLevelH(Node<T>* node, T val, int level) const {
        if (node == nullptr) 
          return -1;
        if (node->data == val) 
          return level; 
        int l = findLevelH(node->left, val, level + 1);
        if (l != -1) return l;
    
        return findLevelH(node->right, val, level + 1);
    }

//display nodes at a specific level
void displayLevelH(Node<T>* node, int currentLevel, int targetLevel) const {
        if (node == nullptr)
          return;
        if (currentLevel == targetLevel) {
            cout << node->data << " ";
            return;
        }
        displayLevelH(node->left, currentLevel + 1, targetLevel);
        displayLevelH(node->right, currentLevel + 1, targetLevel);
}
void mirrorImageH(Node<T>* node) {
    if (node == nullptr) {
        return;
    }
    swap(node->left, node->right);
    mirrorImageH(node->left);
    mirrorImageH(node->right);
}
//delete subtree
// 

public:
Binarytree() {
        root = nullptr;
    }

~Binarytree() {
        removetree(root);
    }

bool isEmpty() const {
        return (root == nullptr);
    }

int size() const {
        int h = getHeight(root);
        return pow(2, h) - 1;
    }
//set root
void setRoot(T v) {
        if (root == nullptr) {
            root = new Node<T>(v);
        } else {
            root->data = v;
        }
    }

//  getRoot
T getRoot() const {
        if (isEmpty()) {
            cout << "Tree is empty!" << endl;
            return T();
        }
        return root->data;
    }

// setLeftChild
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

//  setRightChild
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
//get parent Node
T getParent(T nodeVal) const {
        Node<T>* target = findNode(root, nodeVal);
        if (target == nullptr || target == root) {
            cout << "Parent does not exist!" << endl;
            return T();
        }
        Node<T>* pNode = getParentNode(root, target);
        return (pNode != nullptr) ? pNode->data : T();
    }
//delte that node and also its childeren and can be descendent
void remove(T nodeVal) {
        if (root != nullptr && root->data == nodeVal) {
            removetree(root);
            root = nullptr;
            return;
        }
        Node<T>* target = findNode(root, nodeVal);
        if (target == nullptr) return;

        Node<T>* pNode = getParentNode(root, target);
        if (pNode != nullptr) {
            if (pNode->left == target) {
                removetree(pNode->left);
                pNode->left = nullptr;
            } else if (pNode->right == target) {
                removetree(pNode->right);
                pNode->right = nullptr;
            }
        }
}
//paranthesized view:
void parenthesizedview(){
   
    displayParenthesizedviewH(root);
}
//display ancestors
void displayAncestors(T nodeVal) {
        Node<T>* target = findNode(root, nodeVal);
        if (target == nullptr || target == root) {
            cout << "No ancestors found." << endl;
            return;
        }
        cout << "Ancestors of " << nodeVal << ": ";
        Node<T>* curr = getParentNode(root, target);
        while (curr != nullptr) {
            cout << curr->data << " ";
            curr = getParentNode(root, curr);
        }
        cout << endl;
    }
// countNodes
    int countNodes() const {
        return countnodesH(root);
    }

// countLeaves
int countLeaves() const {
        return countLeavesH(root);
    }

// countInternalNodes
int countInternalNodes() const {
        return countNodes() - countLeaves();
    }

// countNodesWithOneChild
int countNodesWithOneChild() const {
        return countnodes_oneChildH(root);
    }
//update node
void updateNode(T oldVal, T newVal) {
        Node<T>* target = findNode(root, oldVal);
        if (target != nullptr) {
            target->data = newVal;
        } else {
            cout << "Node not found for update." << endl;
        }
    }
//get sibling
T getSibling(T nodeVal) const {
        Node<T>* target = findNode(root, nodeVal);
        if (target == nullptr || target == root) {
            cout << "No sibling exists." << endl;
            return T();
        }
        Node<T>* p = getParentNode(root, target);
        if (p != nullptr) {
            if (p->left == target && p->right != nullptr) {
                return p->right->data;
            } else if (p->right == target && p->left != nullptr) {
                return p->left->data;
            }
        }
        cout << "No sibling exists" << endl;
        return T();
    }
//descendents
void displayDescendents(T nodeVal) const {
        Node<T>* target = findNode(root, nodeVal);
        if (target == nullptr) {
            cout << "Node not found" << endl;
            return;
        }
        cout << "Descendants :" << nodeVal << ": ";
        queue<Node<T>*> q;
        if (target->left) q.push(target->left);
        if (target->right) q.push(target->right);

        while (!q.empty()) {
            Node<T>* curr = q.front();
            q.pop();
            cout << curr->data << " ";
            if (curr->left)
              q.push(curr->left);
            if (curr->right)
              q.push(curr->right);
        }
        cout << endl;
    }

// heightOfTree
void heightOfTree() const {
        cout << "Actual Height: " << getHeight(root) - 1 << endl;
    }

// preOrder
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
//dispkay level
void displayLevel(int levelNo) const {
        cout << "Nodes on Level " << levelNo << ": ";
        displayLevelH(root,0, levelNo);
        cout << endl;
}
//reversal order

void reverseLevelOrder() const {
        cout << "Reverse Level Order: ";
        if (root == nullptr) {
            cout << endl;
            return;
        }
        queue<Node<T>*> q;
        stack<T> s;
        q.push(root);
        while (!q.empty()) {
            Node<T>* curr = q.front();
            q.pop();
            s.push(curr->data);
            if (curr->right) q.push(curr->right);
            if (curr->left) q.push(curr->left);
        }
        while (!s.empty()) {
            cout << s.top() << " ";
            s.pop();
        }
        cout << endl;
    }
//is leaf or not
bool isLeaf(T nodeVal) const {
        Node<T>* target = findNode(root, nodeVal);
        if (target == nullptr) 
          return false;
        return (target->left == nullptr && target->right == nullptr);
    }

//display leaves
void displayLeaves() const {
        cout << "Leaves: ";
        queue<Node<T>*> q;
        if (root) q.push(root);
        while (!q.empty()) {
            Node<T>* curr = q.front();
            q.pop();
            if (curr->left == nullptr && curr->right == nullptr) {
                cout << curr->data;
            }
            if (curr->left) 
             q.push(curr->left);
            if (curr->right) 
              q.push(curr->right);
        }
        cout << endl;
}
//check internal node
int isinternalnode()const{
    return countInternalNodesH(root);
}
//check external node
int isexternalnode(T node){
 return countExternalNodesH(root);
}
//mirror image
void mirrorimage(){
    
    mirrorImageH(root);
    cout<<"mirror image is";
}
//spiral order

void spiralOrder() const {
        cout << "spiral order: ";
        if (root == nullptr) {
            cout << endl;
            return;
        }
       
        queue<Node<T>*> q;
        q.push(root);
        bool leftToRight = true;

        while (!q.empty()) {
            int levelSize = q.size();
            stack<T> levelstack;
            for(int i = 0; i< levelSize; i++){
            Node<T>* curr = q.front();
            q.pop();
            if (leftToRight)
            {
            cout << curr->data << " ";
            }
            else{
                levelstack.push(curr->data);
            }
            if (curr->left)
              q.push(curr->left);
            if (curr->right) 
              q.push(curr->right);
    }
    if (!leftToRight) {
            while (!levelstack.empty()) {
                cout << levelstack.top() << " ";
                levelstack.pop();
            }
        }
        leftToRight = !leftToRight;
 }
        cout << endl;
}



//display the whole path of a node
void displayPath(T node){
   Node<T>* target = findNode(root, node);
    if (target == nullptr) {
        cout << "node not found" << endl;
        return;
    }
    stack<T> pathStack;
    Node<T>* curr = target;
   while (curr != nullptr) {
        pathStack.push(curr->data);
        curr = getParentNode(root, curr);
    }
    while (!pathStack.empty()) {
        cout << pathStack.top();
        pathStack.pop();
        if (!pathStack.empty()) {
            cout << " -> ";
        }
    }
    cout << endl;
}
//level order with levels
void levelOrderwithlevels() const {
cout << "LevelOrder: ";
        if (root == nullptr) {
            cout << endl;
            return;
        }
        
        queue<Node<T>*> q;
        queue<int> qc_l;
        q.push(root);
        qc_l.push(1);
        while (!q.empty()) {
            Node<T>* curr = q.front();
            q.pop();
            int currentLevel = qc_l.front();
            qc_l.pop();
            cout << curr->data << "- "<<currentLevel<<endl;
             if(curr->left){
              q.push(curr->left);
              qc_l.push(currentLevel+1);}
             if(curr->right) {
               q.push(curr->right);
               qc_l.push(currentLevel+1);}
        }
        cout << endl;
}

//is full binary
bool isFullBinaryTree(){
	
   return isbinaryfullH(root);
}
//smallest value
T findMax(){
		
	return findmaxH(root);
}
T findMin(){
		
	return findminH(root);
}
bool isCompleteBinaryTree(){

	return iscompleteH(root);	
}
//count smaller
int countSmaller(T k){
	Node<int>*r  = root;
	if(r == nullptr){
	return 0;
	}
	int count =0;
    queue<Node<T>*> q;
	q.push(root);
	while(!q.empty()){
	Node<T> *curr = q.front();
	q.pop();
	if(curr->data < k){
		count++;
		
	}
	if(curr->left){
		q.push(curr->left);
	}
    if(curr->right){
    	q.push(curr->right);
	}
}
return count;	
}
//equal
int countEqual(T k){
	Node<int> *r = root; 
	if(r == nullptr){
	return 0;
	}
	int count =0;
    queue<Node<T>*> q;
	q.push(root);
	while(!q.empty()){
	Node<T> *curr = q.front();
	q.pop();
	if(curr->data ==k){
		//k = curr->data;
		count++;
	
	}
	
	if(r ->left){
		q.push(r->left);
	}
    if(r->right){
    	q.push(r->right);
	}
		
	}
	return count;	
}
int widthOfTree(){
	Node<int>*r  = root;
	return widthoftreeH(r);
}
//in range
int countInRange(T a, T b){

	return inrangeH(a,b);
}

};
int main(){
    Binarytree<int> tree;
    tree.setRoot(50);
    tree.setRightChild(50,3 );

    tree.setLeftChild(50,2);
    tree.setLeftChild(3,4);
    tree.setRightChild(3,5);
	
    tree.setLeftChild(2,8);
    tree.setRightChild(2,5);
    
    tree.displayAncestors(2);
    bool fullbinary = tree.isFullBinaryTree();
 if(fullbinary == true){
	cout<<"it is a full binary tree"<<endl;
}
 else
 cout<<"not a full binary tree";
cout<< tree.widthOfTree();
tree.displayLevel(3);
 //cout<<tree.findMax();
   //cout<<tree.findMin();
    //tree.parenthesizedview();
    //cout<<tree.countSmaller(5);
    //cout<<tree.countEqual(4);
    // tree.spiralOrder();
     tree.mirrorimage();
     tree.levelOrder();
   // tree.levelOrderwithlevels();
    bool completebt = tree.isCompleteBinaryTree();
 if(completebt== true){
	cout<<"it is a full complete tree"<<endl;
}
 else
 cout<<"not a complete  tree";

}