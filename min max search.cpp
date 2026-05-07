#include <iostream>
#include <utility> // for std::pair
using namespace std;

pair<int, int> minMaxSearch(int arr[], int left, int right) {

    if (left == right) {
        return {arr[left], arr[left]};
    }

    if (right == left + 1) {
        if (arr[left] < arr[right]) {
            return {arr[left], arr[right]};
        } else {
            return {arr[right], arr[left]};
        }
    }

    int mid = left + (right - left) / 2;

    pair<int, int> leftResult = minMaxSearch(arr, left, mid);
    pair<int, int> rightResult = minMaxSearch(arr, mid + 1, right);

    int overallMin = (leftResult.first < rightResult.first) ? leftResult.first : rightResult.first;
    int overallMax = (leftResult.second > rightResult.second) ? leftResult.second : rightResult.second;

    return {overallMin, overallMax};
}

int main() {
    int arr[] = {100, 11, 85, 23, 5, 38};
    int n = sizeof(arr) / sizeof(arr[0]);

    pair<int, int> result = minMaxSearch(arr, 0, n - 1);
    cout << "Minimum element is " << result.first << endl;
    cout << "Maximum element is " << result.second << endl;

    return 0;
}
