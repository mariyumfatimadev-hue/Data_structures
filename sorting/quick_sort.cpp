#include<iostream>
using namespace std;
int partition(int A[], int p , int r){
    int x = A[r];
    int i = p-1;
    for(int j = p; j < r; j++){
        if(A[j]< x){
            i = i+1;
            swap(A[i],A[j]);
        }
    }
    swap(A[i+1], A[r]);
    return i+1;
}
void quicksort(int A[], int p, int r){
    if(p<r){
int q = partition(A,p,r);
quicksort(A,p,q-1);
quicksort(A,q+1,r);
    }
}
int main(){
    int arr[] = {2,8,7,1,3,6,5,4};
    int n = sizeof(arr)/sizeof(arr[0]);
    quicksort(arr, 0,n-1);
    for(int i = 0; i< n; i++){
        cout<<arr[i] <<" ";
    }
    cout<<endl;
    return 0;
}