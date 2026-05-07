#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
using namespace std;

// ---------------- Sorting Algorithms ----------------

void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[minIndex])
                minIndex = j;
        swap(arr[i], arr[minIndex]);
    }
}

void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    bool swapped;
    for (int i = 0; i < n - 1; i++) {
        swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break; // optimization
    }
}

// ---------------- Time Measurement Function ----------------

double measureTime(void (*sortFunction)(vector<int>&), vector<int> arr) {
    auto start = chrono::high_resolution_clock::now();
    sortFunction(arr);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> elapsed = end - start;
    return elapsed.count();
}

// ---------------- Main Program ----------------

int main() {
    // Different array sizes for experiment
    int sizes[] = {1000, 5000, 10000};

    cout << "Sorting Algorithm Time Complexity Experiment\n";
    cout << "------------------------------------------------\n";

    for (int n : sizes) {
        vector<int> arr(n);

        // Fill the array with random numbers
        for (int i = 0; i < n; i++)
            arr[i] = rand() % n;

        cout << "\nn = " << n << "\n";

        double t1 = measureTime(insertionSort, arr);
        double t2 = measureTime(selectionSort, arr);
        double t3 = measureTime(bubbleSort, arr);

        cout << "Insertion Sort  : " << t1 << " ms (O(n^2))\n";
        cout << "Selection Sort  : " << t2 << " ms (O(n^2))\n";
        cout << "Bubble Sort     : " << t3 << " ms (O(n^2))\n";
    }

    return 0;
}
