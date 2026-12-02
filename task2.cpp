#include <iostream>
using namespace std;

long long cmpCount = 0, swapCount = 0;
void resetCounters() { cmpCount = swapCount = 0; }

void printArray(const int arr[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) cout << arr[i] << (i + 1 < n ? ", " : "");
    cout << "}";
}
void copyArray(const int src[], int dst[], int n) { for (int i = 0; i < n; i++) dst[i] = src[i]; }
bool isSorted(const int a[], int n) { for (int i = 1; i < n; i++) if (a[i-1] > a[i]) return false; return true; }

void selectionSort(int arr[], int n, bool verbose = false) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            cmpCount++;
            if (arr[j] < arr[minIdx]) minIdx = j;
        }
        if (minIdx != i) {                      //swap only when minimum is elsewhere
            int t = arr[i]; arr[i] = arr[minIdx]; arr[minIdx] = t;
            swapCount++;
        }
        if (verbose) { cout << "  Pass " << i + 1 << ": "; printArray(arr, n); cout << "\n"; }
    }
}

int main() {
    cout << "============= TASK 2: SELECTION SORT =============\n";
    int inputs[2][5] = { {6, 2, 4, 5, 1}, {1, 2, 4, 5, 6} };
    for (int k = 0; k < 2; k++) {
        int a[5];
        cout << "\nInput: "; printArray(inputs[k], 5); cout << "\n";
        copyArray(inputs[k], a, 5); resetCounters(); // fresh copy each time
        selectionSort(a, 5, true);
        cout << "  Comparisons = " << cmpCount << ", Swaps = " << swapCount << "\n";
    }

    //Tests
    cout << "\n------- Extra tests ---------\n";
    int t1[5] = {6, 5, 4, 2, 1}, t2[5] = {4, -1, 4, 2, -1}, t3[1] = {7}, t4[1] = {0};
    const int* ts[4] = {t1, t2, t3, t4};
    int ns[4] = {5, 5, 1, 0};
    for (int k = 0; k < 4; k++) {
        int* a = new int[ns[k] > 0 ? ns[k] : 1];
        copyArray(ts[k], a, ns[k]); resetCounters();
        selectionSort(a, ns[k]);
        cout << "n=" << ns[k] << " -> "; printArray(a, ns[k]);
        cout << (isSorted(a, ns[k]) ? "  PASS" : "  FAIL")
             << "  (cmp=" << cmpCount << ", swaps=" << swapCount << ")\n";
        delete[] a;
    }
    return 0;
}