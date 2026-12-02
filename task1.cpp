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

//n - 1 passes, shrinking unsorted portion
void bubbleSort(int arr[], int n, bool verbose = false) {
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            cmpCount++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                swapCount++;
            }
        }
        if (verbose) { cout << "  Pass " << pass + 1 << ": "; printArray(arr, n); cout << "\n"; }
    }
}

//stop after a pass with no swaps
void bubbleSortOptimized(int arr[], int n, bool verbose = false) {
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            cmpCount++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                swapCount++;
                swapped = true;
            }
        }
        if (verbose) { cout << "  Pass " << pass + 1 << ": "; printArray(arr, n); cout << "\n"; }
        if (!swapped) break;
    }
}

int main() {
    cout << "============= TASK 1: BUBBLE SORT =============\n";
    int inputs[2][5] = { {6, 2, 4, 5, 1}, {1, 2, 4, 5, 6} };
    for (int k = 0; k < 2; k++) {
        int a[5];
        cout << "\nInput: "; printArray(inputs[k], 5); cout << "\n";

        copyArray(inputs[k], a, 5); resetCounters();
        cout << "Normal bubble sort:\n";
        bubbleSort(a, 5, true);
        cout << "  Comparisons = " << cmpCount << ", Swaps = " << swapCount << "\n";

        copyArray(inputs[k], a, 5); resetCounters();
        cout << "Optimized bubble sort:\n";
        bubbleSortOptimized(a, 5, true);
        cout << "  Comparisons = " << cmpCount << ", Swaps = " << swapCount << "\n";
    }

    // Tests
    cout << "\n--------- Extra tests ----------\n";
    int t1[5] = {6, 5, 4, 2, 1}, t2[5] = {4, -1, 4, 2, -1}, t3[1] = {7}, t4[1] = {0};
    const int* ts[4] = {t1, t2, t3, t4};
    int ns[4] = {5, 5, 1, 0};
    for (int k = 0; k < 4; k++) {
        for (int v = 0; v < 2; v++) {
            int* a = new int[ns[k] > 0 ? ns[k] : 1];
            copyArray(ts[k], a, ns[k]); resetCounters();
            if (v == 0) bubbleSort(a, ns[k]); else bubbleSortOptimized(a, ns[k]);
            cout << (v == 0 ? "normal    " : "optimized ") << "n=" << ns[k] << " -> ";
            printArray(a, ns[k]);
            cout << (isSorted(a, ns[k]) ? "  PASS" : "  FAIL")
                 << "  (cmp=" << cmpCount << ", swaps=" << swapCount << ")\n";
            delete[] a;
        }
    }
    return 0;
}