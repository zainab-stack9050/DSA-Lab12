#include <iostream>
using namespace std;

long long cmpCount = 0, shiftCount = 0;
void resetCounters() { cmpCount = shiftCount = 0; }

void printArray(const int arr[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) cout << arr[i] << (i + 1 < n ? ", " : "");
    cout << "}";
}
void copyArray(const int src[], int dst[], int n) { for (int i = 0; i < n; i++) dst[i] = src[i]; }
bool isSorted(const int a[], int n) { for (int i = 1; i < n; i++) if (a[i-1] > a[i]) return false; return true; }

void insertionSort(int arr[], int n, bool verbose = false) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        int shifted = 0;
        while (j >= 0) {                  //check j >= 0 before accessing arr[j]
            cmpCount++;                   
            if (arr[j] > key) {           //strict '>' keeps equal keys stable
                arr[j + 1] = arr[j];      //shifting right 
                shiftCount++;
                shifted++;
                j--;
            } else {
                break;                    //failed comparison ends the loop but is still counted
            }
        }
        arr[j + 1] = key;             
        if (verbose) {
            cout << "  i=" << i << " key=" << key << " shifts=" << shifted << " -> ";
            printArray(arr, n); cout << "\n";
        }
    }
}

int main() {
    cout << "============= TASK 3: INSERTION SORT =============\n";
    int mixed[5] = {6, 2, 4, 5, 1};
    int a[5];

    cout << "\nTrace of {6, 2, 4, 5, 1}:\n";
    copyArray(mixed, a, 5); resetCounters();
    insertionSort(a, 5, true);
    cout << "  Comparisons = " << cmpCount << ", Shifts = " << shiftCount << "\n";

    int sorted[5] = {1, 2, 4, 5, 6}, reverse[5] = {6, 5, 4, 2, 1}, nearly[5] = {1, 2, 4, 3, 5};
    int* sets[3] = {sorted, reverse, nearly};
    const char* names[3] = {"Sorted", "Reverse sorted", "Nearly sorted"};
    for (int k = 0; k < 3; k++) {
        copyArray(sets[k], a, 5); resetCounters();
        cout << "\n" << names[k] << " "; printArray(sets[k], 5); cout << ":\n";
        insertionSort(a, 5, true);
        cout << "  Comparisons = " << cmpCount << ", Shifts = " << shiftCount << "\n";
    }

    // Tests
    cout << "\n------------- Extra tests ---------------\n";
    int t2[5] = {4, -1, 4, 2, -1}, t3[1] = {7}, t4[1] = {0};
    const int* ts[3] = {t2, t3, t4};
    int ns[3] = {5, 1, 0};
    for (int k = 0; k < 3; k++) {
        int* b = new int[ns[k] > 0 ? ns[k] : 1];
        copyArray(ts[k], b, ns[k]); resetCounters();
        insertionSort(b, ns[k]);
        cout << "n=" << ns[k] << " -> "; printArray(b, ns[k]);
        cout << (isSorted(b, ns[k]) ? "  PASS" : "  FAIL")
             << "  (cmp=" << cmpCount << ", shifts=" << shiftCount << ")\n";
        delete[] b;
    }
    return 0;
}