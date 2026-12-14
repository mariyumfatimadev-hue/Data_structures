#include <iostream>
#include<cmath>
using namespace std;

void mergeTwoArrays(const int *A, int n, const int *B, int m, int *C) {
    int i = 0;
    int j = 0;
    int k = 0;

    while (i < n && j < m) {
        if (A[i] <= B[j]) {
            C[k++] = A[i++];
        } else {
            C[k++] = B[j++];
        }
    }

    while (i < n) {
        C[k++] = A[i++];
    }

    while (j < m) {
        C[k++] = B[j++];
    }
}

void heapifyDown(int *arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) {
        largest = left;
    }
    if (right < n && arr[right] > arr[largest]) {
        largest = right;
    }

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapifyDown(arr, n, largest);
    }
}

void buildMaxHeap(int *arr, int n) {
    if (n <= 0) return;
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyDown(arr, n, i);
    }
}

void heapSort(int *arr, int n) {
    buildMaxHeap(arr, n);
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapifyDown(arr, i, 0);
    }
}

int main() {
    int A[] = {2, 7, 10};
    int B[] = {1, 5, 8, 12};
    int n = sizeof(A) / sizeof(A[0]);
    int m = sizeof(B) / sizeof(B[0]);
    int total = n + m;

    int *C = new int[total];
    mergeTwoArrays(A, n, B, m, C);
    heapSort(C, total);
cout<<"combined heap sorted";
    for (int i = 0; i < total; i++) {
        cout << C[i] << " ";
    }
    cout << endl;
    delete[] C;
    return 0;
}