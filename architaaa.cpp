#include <iostream>
#include <vector>
#include <chrono>

using namespace std;
using namespace chrono;

void printArray(const vector<int>& arr) {
    for (int num : arr)
        cout << num << " ";
    cout << endl;
}

void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }

        arr[j + 1] = key;
    }
}

void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j) {
            if (arr[j] < arr[minIdx])
                minIdx = j;
        }
        swap(arr[i], arr[minIdx]);
    }
}

void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    bool swapped;
    for (int i = 0; i < n - 1; ++i) {
        swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped)
            break;
    }
}

template <typename Func>
void sortAndMeasure(vector<int> arr, Func sortFunc, const string& sortName) {
    cout << "\n" << sortName << ":\n";
    auto start = high_resolution_clock::now();
    sortFunc(arr);
    auto stop = high_resolution_clock::now();

    auto duration = duration_cast<microseconds>(stop - start);
    printArray(arr);
    cout << "Time taken by " << sortName << ": " << duration.count() << " microseconds\n";
}

int main() {
    vector<int> originalArray;
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter " << n << " integers:\n";
    originalArray.resize(n);
    for (int i = 0; i < n; ++i)
        cin >> originalArray[i];

    sortAndMeasure(originalArray, insertionSort, "Insertion Sort");
    sortAndMeasure(originalArray, selectionSort, "Selection Sort");
    sortAndMeasure(originalArray, bubbleSort, "Bubble Sort");

    return 0;
}
