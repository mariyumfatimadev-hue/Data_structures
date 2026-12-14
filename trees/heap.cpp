#include<iostream>
#include<cmath>
using namespace std;
void heapifydown(int *A, int n, int i){
    int largest = i;
    int l = 2*i+1;
    int r = 2*i+2;
    if(l<n && A[l]>A[largest]){
        largest = l;
    }
    if(r<n && A[r]>A[largest]){
        largest = r;
    }
    if(largest != i){
        swap(A[i], A[largest]);
        heapifydown(A,n,largest);
    }
}
void buildheap(int*A, int n){
for(int i =(n-1)/2; i>=0; i--){
    heapifydown(A,n,i);
}
}
//HEAP SORT
void ascendingsort(int* A, int n){
    buildheap(A,n);
    for(int i =n-1;i>=0; i--){
        swap(A[0],A[i]);
        heapifydown(A,i,0);
    }
}
//INCREASE KEY
void increasekey(int *A, int n,int i , int key){
    if(i<0 || i>=n||A[i]>key){
        return;
    }
    A[i] = key;
    while(i>0 && A[i]>A[(i-1)/2]){
        //heapify up
        swap(A[i],A[(i-1)/2]);
        i=(i-1)/2;
    }
}
//DECREASE KEY
void decreasekey(int *A,int n,int i,int key){
    if(i<0 || i>=n||A[i]<key)
     return;
     A[i] = key;
    heapifydown(A,n,i);
     
}
class heaptree{
int *data; 
bool *status;
int height;
int noofelements;
int totalsize;
public:
heaptree() : heaptree(3)
 {

 }  
heaptree(int h){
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
heaptree(const heaptree &other) {
    height = other.height;
    totalsize = other.totalsize;
    data = new int[totalsize];
    noofelements = other.noofelements;
    status = new bool[totalsize];
    for (int i = 0; i < totalsize; i++) {
        data[i] = other.data[i];
        status[i] = other.status[i];
    }
}
//assigmentbinarytree
heaptree operator=(const heaptree &other) {
    if (this != &other) {          
        delete[] data;
        delete[] status;
        height = other.height;
        totalsize = other.totalsize;
        noofelements = other.noofelements;
        data = new int[totalsize];
        status = new bool[totalsize];
        for (int i = 0; i < totalsize; i++) {
            data[i] = other.data[i];
            status[i] = other.status[i];
        }
    }
    return *this;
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
    noofelements = count;
    return count;
}
//HEAPIFYUP
void heapifyup(int i){
int parent = (i-1)/2;
if(data[parent]<data[i]){
    swap(data[i], data[parent]);
    heapifyup(parent);
}
}
//HEAPIFY DOWN
void heapifydown(int i){
    int largest = i;
    int l = 2*i+1;
    int r = 2*i+2;
    if(l<noofelements && data[l]>data[largest]){
        largest = l;
    }
    if(r<noofelements && data[r]>data[largest]){
        largest = r;
    }
    if(largest != i){
        swap(data[i], data[largest]);
        heapifydown(largest);
    }
}
//BUILD HEAPIFY
void buildheapify(){
    for(int i = noofelements/2 -1; i>=0; i--){
        heapifydown(i);
    }
}
//BUILD
void build(int *arr, int n) {
        if (n > totalsize) {
            cout <<  "array size exceeds heap capacity " << totalsize;
            n = totalsize;
        }
        for (int i = 0; i < totalsize; i++) {
            if (i < n) {
                data[i] = arr[i];
                status[i] = true;
            } else {
                data[i] = 0;
                status[i] = false;
            }
        }
        noofelements = n;
        buildheapify();
    }
//REMOVE AT INDEX
bool removeAt(int idx) {
    if (idx < 0 || idx >= noofelements || !status[idx]) {
        cout << "Invalid" << endl;
        return false;
    }

    int lastIdx = noofelements - 1;
    swap(data[idx], data[lastIdx]);
    data[lastIdx] = 0;
    status[lastIdx] = false;
    noofelements--;
    if (idx < noofelements && status[idx]) {
        heapifydown(idx);
    }

    return true;
}
~heaptree() {
        delete[] data;
        delete[] status;
    }
};
int main(){
    heaptree obj(4);
int arr[] = {10,8,9,5,6,4,7,1,2,3,15};
   //obj.build(arr,11);
   ascendingsort(arr,11);
   for (int i = 0; i < 11; i++) {
        cout << arr[i] << " ";
    }
   //obj.heapifyup(10);
    // obj.levelorder();
    // obj.preorder();
    // obj.inorder();
    // obj.postorder();
    //obj.getheight();
}