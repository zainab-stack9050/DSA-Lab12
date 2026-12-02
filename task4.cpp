#include <iostream>
using namespace std;

long long cmpCount = 0, swapCount = 0;
void resetCounters() { cmpCount = swapCount = 0; }

bool traceQuick = false;   //print details after every partition
int traceN = 0;            //size of the array being traced

void printArray(const int arr[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) cout << arr[i] << (i + 1 < n ? ", " : "");
    cout << "}";
}
//prints the array with the pivot position marked
void printMarked(const int arr[], int n, int pivotIdx) {
    cout << "{";
    for (int k = 0; k < n; k++) {
        if (k == pivotIdx) cout << "[" << arr[k] << "]"; else cout << arr[k];
        if (k + 1 < n) cout << ", ";
    }
    cout << "}";
}
void copyArray(const int src[], int dst[], int n) { for (int i = 0; i < n; i++) dst[i] = src[i]; }
bool isSorted(const int a[], int n) { for (int i = 1; i < n; i++) if (a[i-1] > a[i]) return false; return true; }

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        cmpCount++;                              //compare arr[j] with pivot
        if (arr[j] <= pivot) {
            i++;
            if (i != j) {
                int t = arr[i]; arr[i] = arr[j]; arr[j] = t;
                swapCount++;
            }
        }
    }
    if (i + 1 != high) {
        int t = arr[i + 1]; arr[i + 1] = arr[high]; arr[high] = t;
        swapCount++;
    }
    return i + 1;                                //final index of pivot
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        if (traceQuick) {
            cout << "  partition(" << low << "," << high << "): pivot value = " << arr[p]
                 << ", pivot index = " << p << "\n    array: ";
            printMarked(arr, traceN, p);
            cout << "\n    left range = [" << low << ".." << p - 1
                 << "], right range = [" << p + 1 << ".." << high << "]\n";
        }
        quickSort(arr, low, p - 1);              //pivot excluded from both calls
        quickSort(arr, p + 1, high);
    }
}

// Step-by-step trace of the first partition (low, high, pivot, i, j)
void traceFirstPartition(const int src[], int n) {
    int a[16]; copyArray(src, a, n);
    int low = 0, high = n - 1, pivot = a[high], i = low - 1;
    cout << "First partition trace: low=" << low << ", high=" << high << ", pivot=" << pivot << "\n";
    for (int j = low; j <= high - 1; j++) {
        cout << "  j=" << j << " arr[j]=" << a[j] << " ";
        if (a[j] <= pivot) {
            i++;
            int t = a[i]; a[i] = a[j]; a[j] = t;
            cout << "<= pivot -> i=" << i << ", swap arr[" << i << "] & arr[" << j << "] -> ";
        } else {
            cout << "> pivot  -> i=" << i << ", no swap -> ";
        }
        printArray(a, n); cout << "\n";
    }
    int t = a[i + 1]; a[i + 1] = a[high]; a[high] = t;
    cout << "  Final swap arr[" << i + 1 << "] & arr[" << high << "] -> ";
    printMarked(a, n, i + 1);
    cout << "  (pivot index = " << i + 1 << ")\n";
}

int main() {
    cout << "============= TASK 4: QUICK SORT (LOMUTO) =============\n";
    int base[5] = {6, 2, 4, 5, 3};
    traceFirstPartition(base, 5);

    int a[5];
    cout << "\nFull recursive sort of {6, 2, 4, 5, 3}:\n";
    copyArray(base, a, 5); resetCounters();
    traceQuick = true; traceN = 5;
    quickSort(a, 0, 4);
    traceQuick = false;
    cout << "  Result: "; printArray(a, 5);
    cout << "\n  Comparisons = " << cmpCount << ", Swaps = " << swapCount << "\n";

    int t1[5] = {1, 2, 3, 4, 5}, t2[5] = {5, 4, 3, 2, 1}, t3[5] = {3, 3, 3, 3, 3};
    int* sets[3] = {t1, t2, t3};
    const char* names[3] = {"Sorted", "Reverse sorted", "All equal"};
    for (int k = 0; k < 3; k++) {
        copyArray(sets[k], a, 5); resetCounters();
        cout << "\n" << names[k] << " "; printArray(sets[k], 5); cout << ":\n";
        traceQuick = true; traceN = 5;
        quickSort(a, 0, 4);
        traceQuick = false;
        cout << "  Result: "; printArray(a, 5);
        cout << "  Comparisons = " << cmpCount << "\n";
    }
        // Comparison counts on the lab's table inputs (for Testing and Comparison)
    cout << "\n--- Comparison inputs ---\n";
    int c1[5] = {6, 2, 4, 5, 1}, c2[5] = {1, 2, 4, 5, 6}, c3[5] = {6, 5, 4, 2, 1};
    int* cs[3] = {c1, c2, c3};
    const char* cnames[3] = {"Mixed", "Sorted", "Reverse"};
    for (int k = 0; k < 3; k++) {
        copyArray(cs[k], a, 5); resetCounters();
        quickSort(a, 0, 4);
        cout << cnames[k] << " "; printArray(cs[k], 5);
        cout << " -> "; printArray(a, 5);
        cout << "  Comparisons = " << cmpCount << ", Swaps = " << swapCount << "\n";
    }

    // Tests (empty array uses low = 0, high = -1)
    cout << "\n--- Extra tests ---\n";
    int e1[5] = {4, -1, 4, 2, -1}, e2[1] = {7}, e3[1] = {0};
    const int* es[3] = {e1, e2, e3};
    int ns[3] = {5, 1, 0};
    for (int k = 0; k < 3; k++) {
        int* b = new int[ns[k] > 0 ? ns[k] : 1];
        copyArray(es[k], b, ns[k]); resetCounters();
        quickSort(b, 0, ns[k] - 1);
        cout << "n=" << ns[k] << " -> "; printArray(b, ns[k]);
        cout << (isSorted(b, ns[k]) ? "  PASS" : "  FAIL")
             << "  (cmp=" << cmpCount << ", swaps=" << swapCount << ")\n";
        delete[] b;
    }
    return 0;
}