#include <iostream>
using namespace std;

int partition(int A[], int p, int r) {
    int x = A[r];
    int i = p - 1;

    for (int j = p; j < r; j++) {
        if (A[j] <= x) {
            i++;
            swap(A[i], A[j]);
        }
    }
    swap(A[i + 1], A[r]);
    return i + 1;
}

int quickSelect(int A[], int p, int r, int targetIndex) {
    while (p <= r) {
        int q = partition(A, p, r);
        if (q == targetIndex) {
            return A[q];
        }
		 else if (targetIndex < q) {
            r = q - 1;
        } 
		else {
            p = q + 1;
        }
    }
    return -1;
}

void copyArray(const int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

int kthMin(const int arr[], int n, int k) {
    int* temp = new int[n];
    copyArray(arr, temp, n);
    int ans = quickSelect(temp, 0, n - 1, k - 1);
    delete[] temp;
    return ans;
}

int kthMax(const int arr[], int n, int k) {
    int* temp = new int[n];
    copyArray(arr, temp, n);
    int ans = quickSelect(temp, 0, n - 1, n - k);
    delete[] temp;
    return ans;
}

int main() {
    int arr[] = {2, 8, 7, 1, 3, 6, 5, 4};
    int n = sizeof(arr) / sizeof(arr[0]);
    int k;

    cout << "Array: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }

    cout << "enter k ";
    cin >> k;

    if (k < 1 || k > n) {
        cout << "invalid" << endl;
        return 0;
    }

    cout << k << "-th Min: " << kthMin(arr, n, k) << endl;
    cout << k << "-th Max: " << kthMax(arr, n, k) << endl;

    return 0;
}