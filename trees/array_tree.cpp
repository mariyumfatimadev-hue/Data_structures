#include<iostream>
#include<cmath>
using namespace std;


class binarytree{
    int *data; 
    bool *status;
    int height;
    int totalsize;
public:
binarytree() : binarytree(3)
 {

 }  
binarytree(int h){
    height = h;
    totalsize= pow(2,height) -1;
    data = new int[totalsize];
    status= new bool[totalsize];
    for(int i =0; i<pow(2,height)-1; i++){
        data[i] = 0;
        status[i] = 0;
    }
}

//copy
binarytree(const binarytree &other) {
    height = other.height;
    totalsize = other.totalsize;
    data = new int[totalsize];
    status = new bool[totalsize];
    for (int i = 0; i < totalsize; i++) {
        data[i] = other.data[i];
        status[i] = other.status[i];
    }
}
//assigmentbinarytree
binarytree& operator=(const binarytree &other) {
    if (this != &other) {          
        delete[] data;
        delete[] status;
        height = other.height;
        totalsize = other.totalsize;
        data = new int[totalsize];
        status = new bool[totalsize];
        for (int i = 0; i < totalsize; i++) {
            data[i] = other.data[i];
            status[i] = other.status[i];
        }
    }
    return *this;
}
//set root
void setroot(int n){
    if(status[0] == 0){
        data[0] = n;
        status[0] =1;
    }
}
//set leftchild
void setleftchild(int p, int n){
    for(int i =0; i<pow(2,height) -1; i++){
        if(data[i] == p && status[i] ==1){
            if(2*i+1<pow(2,height)-1 && status[2*i+1] ==0){
                data[2*i+1] = n;
                status[2*i+1] = 1;
                break;
            }
        }
    }
}
//set right child
void setrightchild(int p, int n){
    for(int i =0; i<pow(2,height) -1; i++){
        if(data[i] == p && status[i] ==1){
            if(2*i+2<pow(2,height)-1 && status[2*i+2] ==0){
                data[2*i+2] = n;
                status[2*i+2] = 1;
                break;
            }
        }
    }
}

//level order
void levelorder(){
    cout<<"level order: ";
    for(int i =0; i<pow(2,height) -1; i++){
        if(status[i] ==1 ){
            cout<<data[i]<<" ";
        }
    }
}

// preorder
void preorder(){
    cout<<"preorder:";
    if (status[0] ==1){
        preorderH(0);
    }
    cout << endl;
}
//helper for pre order
void preorderH(int i){
    
    cout<<data[i]<< " ";
    if(2*i+1<totalsize&&status[2*i+1]==1){
        preorderH(2*i+1);
    }
    if(2*i+2<totalsize && status[2*i+2]==1){
        preorderH(2*i+2);
    }
}


// postorder
void postorder(){
    cout<<"postorder:";
    if (status[0] ==1){
        postorderH(0);
    }
    cout << endl;
}
//helper for post order
void postorderH(int i){
    
    if(2*i+1<totalsize &&status[2*i+1]==1){
        postorderH(2*i+1);
    }
    if(2*i+2<totalsize && status[2*i+2]==1){
        postorderH(2*i+2);
    }
     cout<<data[i]<<" ";
}


// inorder
void inorder(){
     cout<<"inorder:";
    if (status[0] ==1){
        inorderH(0);
    }
    cout << endl;
}
//helper for inorder
void inorderH(int i){
   
    if(2*i+1<totalsize &&status[2*i+1]==1){
        inorderH(2*i+1);
    }
    cout<<data[i] << " ";

    if(2*i+2<totalsize && status[2*i+2]==1){
        inorderH(2*i+2);
    }
     
}

//height
void getheight(){
    cout<<"height is:";

   if(status[0] ==1){
    int h = getcurrentheight(0);
        cout << "height is: " << h << endl;
    } else {
        cout << "height is 0" << endl;
    }
   }

 int getcurrentheight(int i){
    if(2*i+2<pow(2,height)-1 && status[2*i+1] ==0&& status[2*i+2]){
        return 1;
    }
    int l = 0, r = 0;
    if(2*i+1<pow(2,height)-1 && status[2*i+1] ==1){
        l = getcurrentheight(2*i+1);
    }
     if(2*i+2<pow(2,height)-1 && status[2*i+2] ==1){
        r = getcurrentheight(2*i+2);
    }
    if(l>r){
        return l+1;

    }
    else
     return r+1;
}
//count nodes
int countnodes(){
    int count = 0;
    for (int i = 0; i < totalsize; i++){
    if(status[i] ==1)
    {
        count++;
    }
    }
    return count;
}
//full binary count leafnodes

int countleafnodes(){
 int leaf = pow(2,height-1);
 return leaf;
}

//half countleaf
int countleafs(){
    int leafs =0 ;
    for (int i = 0; i < totalsize; i++){
        if (status[i] == 1) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            bool leftp = (left >= totalsize || status[left] == 0);
            bool rightp = (right >= totalsize || status[right] == 0);
            if (leftp && rightp){
                leafs++;
            }
    }
}
return leafs;
}


//delete subtree

void deletesubtree(int i){
    for(int i =0; i < totalsize; i++ ){
    if(i >= totalsize || status[i] == 1){
     status[i]  = 0;
     deletesubtree(2*i +1);
     deletesubtree(2*i +2);

    }
}
}


//delete any node
void deletenode(int value){
    bool found = false;
    for(int i =0; i< totalsize; i++){

         if(data[i] == value && status[i] == 1)
        //    status[i] = 0;
        // if(2*i+1<pow(2,height)-1 && status[2*i+1] ==1)
        //   status[2*i+1] =0;
        // if(2*i+2<pow(2,height)-1 && status[2*i+2] ==1)
        //   status[2*i+2] =0; 
        // found = true;
        deletesubtree(i);
        found = true;
        break;

    }
 if(found){
    cout<<"node deleted";
 }
 else{
 cout<<"can't found node";
 }
}

// level wisesum
void levelwisesum(){
   
for(int i = 0; i< height; i++){
    int sum =0;
    int s = pow(2,i)-1;
    int l = pow(2, i + 1) - 2;
    for (int j =s; j<= l && j < totalsize; j++) {
                if (status[j] == 1) {
                    sum += data[j];
                }
            }
}
}

//level wise sum+compare
void levelwisecompare(){
   int max = -99;
   int largest =0;
 for(int i = 0; i< height; i++){
    int sum =0;
    int s = pow(2,i)-1;
    int l = pow(2, i + 1) - 2;
    for (int j =s; j <= l && j < totalsize; j++) {
                if (status[j] == 1) {
                    sum += data[j];
                }
            }
    if(sum>max){
        max = sum;
        largest = l;
        }

}
}


// copying a binary tree
void copytree(const binarytree & other){
    if (this-> height != other.height){
        delete[] data;
        delete[] status;
        height = other.height;
        totalsize = other.totalsize;
         data = new int[totalsize];
         status = new bool[totalsize];
        for (int i = 0; i < totalsize; i++) {
        data[i] = other.data[i];
        status[i] = other.status[i];
    }
    }
}

//compare two trees
bool comparetrees(const binarytree & other ){
    if (this-> height != other.height){
        return false;
    }
    for (int i = 0; i < totalsize; i++) {
        if (this->status[i] != other.status[i]) 
          {
            return false;
          }
        if (this->status[i] == 1 && this->data[i] != other.data[i]) 
          {
            return false;
          }
    }
    return true;
}
//search
bool search(int x){
    for(int i =0; i< totalsize; i++){
        if(data[i] ==x && status[i] ==1){
            return true;
        }
    }
    return false;
}


~binarytree() {
        delete[] data;
        delete[] status;
    }
//get root
int getroot(){
	if(status[0] ==1){
		return data[0];
	}
}
//display ancestor
void displayAncestors(int node){
	int ancestor;
	for(int i =0; i< totalsize; i++){
		if(data[i] == node && status[i] ==1){
			ancestor =data[(i-1)/2];
		}
	}
	cout<<ancestor;
}
//display level no nodes
void displayLevel(int levelNo){
	int s = pow(2, levelNo)-1;
	int l = pow(2, levelNo+1)-2;
	for(int i = s; i<l; i++)
  	   {
  	   	cout<<data[i]<<" ";
	   }

}


//depth of given node
int findLevelOfNode(int node){

int lvl =0;
int temp;
int index;
for(int i =0;i<totalsize; i++){
	if(data[i] == node)
	   index = i;

}
temp = index;
 
while(temp>=0){
	temp = (temp-1)/2;
	lvl++;
}
return lvl;
}
//is empty
bool isEmpty(){
if(status[0] == 0)
 return true;
else
 return false;	
}
//left child
int getLeftChild(int parent){
for(int i =0; i<pow(2,height) -1; i++){
        if(data[i] == parent && status[i] ==1)	{
        	return data[2*i+1];
		}
}
}

//get right child
int getRightChild(int parent){
for(int i =0; i<pow(2,height) -1; i++){
        if(data[i] == parent && status[i] ==1)	{
        	return data[2*i+2];
		}
 }
}

//parathensized view
void displayParenthesizedView(){
	
}



//is leaf
bool isLeaf(int node){
 
    for (int i = 0; i < totalsize; i++){
        if (data[i] == node && status[i] == 1) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            bool leftp = (left >= totalsize || status[left] == 0);
            bool rightp = (right >= totalsize || status[right] == 0);
            if (leftp && rightp){
                return true;
            }
    }
}
return false;
}	
//sibling
int getSibling(int node){
	int index =0;
	for(int i =0; i< totalsize; i++){
		if(data[i] == node && status[i] ==1){
			 index = i;
	    	 if(i %2 == 0){
	    		return data[i-1];
			}
			else
	    	   return data[i+1];
		}
	}
}

//update node
void updateNode(int oldVal, int newVal){
	for(int i =0; i<totalsize; i++ ){
		if(data[i] == oldVal&&status[i] ==1){
			data[i]  = newVal;
		}
		  
	}
}
//count internalnode
int countInternalNodes(){
	int nonleaf=0;
	if(!countleafs()){
		nonleaf++;
	}
	return nonleaf;
}

//display leaves
void displayLeaves(){
	for (int i = 0; i < totalsize; i++){
        if (status[i] == 1) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            bool leftp = (left >= totalsize || status[left] == 0);
            bool rightp = (right >= totalsize || status[right] == 0);
            if (leftp && rightp){
               cout<<data[i];
            }
    }
}
}
//count node with one child
//int countNodesWithOneChild(){
//	int count =0;
//for(int i =0; i< totalsize; i++){
//bool leftp = (left >= totalsize || status[left] == 0);
//bool rightp = (right >= totalsize || status[right] == 0);
//
//}
//}
//reverse level order
void reverseLevelOrder(){
	cout<<"reverse is:";
  for(int i =totalsize-1; i> 0; i--){
		cout<<data[i]<<" ";
	}
	cout<<data[0];
}
//display path
void displaypath(int node){
	 int index =0;
	for(int i =0; i< totalsize; i++){
		if(data[i] == node){
			index =i;
		}
	}
	int current = index;
	while(current>0){
		if(status[current] ==1){
			cout<<data[current]<<" ";
			current = (current -1)/2;
		}
	}
	cout<<data[0];
}



};
int main(){
    binarytree obj(3);
    obj.setroot(8);
    obj.setleftchild(8,5);
    obj.setrightchild(8,4);
    obj.setleftchild(4,9);
    obj.setrightchild(4,1);
    obj.setleftchild(5,3);
    obj.setrightchild(5,2);
   // obj.displayLevel(2);
 obj.displayAncestors(5);
// obj.findLevelOfNode(5);
    if(obj.isLeaf(5)){
 	cout<<" it is leaf";
}
	else
	cout<<"not a leaf";

cout<<obj.getSibling(5);
cout<<obj.countInternalNodes();
 obj.levelorder();
 cout<<"\n";
 obj.reverseLevelOrder();
 obj.displaypath(2);
return 0;
}