#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Item {
    int value, weight;

    Item(int v, int w) : value(v), weight(w) {}
};

bool cmp(Item a, Item b) {
    double r1 = (double)a.value / a.weight;
    double r2 = (double)b.value / b.weight;
    return r1 > r2;
}

double fractionalKnapsack(int W, vector<Item>& items) {

    sort(items.begin(), items.end(), cmp);

    double totalValue = 0.0; // Result (value in knapsack)
    int curWeight = 0;       // Current weight in knapsack

    for (auto& item : items) {
        if (curWeight + item.weight <= W) {

            curWeight += item.weight;
            totalValue += item.value;
        } else {

            int remain = W - curWeight;
            totalValue += item.value * ((double)remain / item.weight);
            break;  // Knapsack is full
        }
    }

    return totalValue;
}

int main() {
    int n, W;
    cout << "Enter number of items: ";
    cin >> n;
    cout << "Enter capacity of knapsack: ";
    cin >> W;

    vector<Item> items;
    cout << "Enter value and weight of each item:\n";
    for (int i = 0; i < n; i++) {
        int v, w;
        cin >> v >> w;
        items.push_back(Item(v, w));
    }

    double maxValue = fractionalKnapsack(W, items);
    cout << "Maximum value in knapsack = " << maxValue << endl;

    return 0;
}
