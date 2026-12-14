#include<iostream>
using namespace std;
void merge(int A[], int s, int m , int e){
    int s1= m-s+1;
    int s2 = e-m;
    int i =0;
    int j =0;
    int k = s;
    int L[s1];
    int R[s2];
    for(int x =0; x<s1; x++){
        L[x] = A[s+x];
    }
    for(int y =0; y<s2; y++){
        R[y] = A[m+1 +y];
    }
    while(i<s1 && j<s2){
        if(L[i]<R[j]){
            A[k] = L[i];
            i++;
        }
        else
         {
            A[k] = R[j];
            j++;
         }
        k++;
    }
    while(i<s1){
        A[k] = L[i];
        i = i+1;
        k = k+1;
    }
    while(j<s2){
        A[k] = R[j];
        j = j+1;
        k = k+1;
    }
}
void merge_sorting(int A[], int s, int e){
int m;
if(s<e){
    m = s+(e-s)/2;
merge_sorting(A,s,m);
merge_sorting(A,m+1,e);
merge(A,s,m,e);
}
}

int main(){
    int arr[] = {2,4,6,9,18,1,3,7,10,12,15};
    int n = sizeof(arr)/sizeof(arr[0]);
    merge_sorting(arr,0,n-1);
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}