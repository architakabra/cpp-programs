#include <iostream>
#include <queue>
#include <unordered_map>
using namespace std;

// A Tree node
struct Node {
    char ch;
    int freq;
    Node* left;
    Node* right;

    Node(char character, int frequency) {
        ch = character;
        freq = frequency;
        left = right = nullptr;
    }
};

// Compare class for priority queue (min-heap)
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;  // min-heap
    }
};

// Function to print Huffman Codes (recursive)
void printCodes(Node* root, string code) {
    if (!root) return;

    // If it's a leaf node (character)
    if (!root->left && !root->right) {
        cout << root->ch << " : " << code << endl;
    }

    // Recur left and right
    printCodes(root->left, code + "0");
    printCodes(root->right, code + "1");
}

// Build Huffman Tree
Node* buildHuffmanTree(const unordered_map<char, int>& freqMap) {
    priority_queue<Node*, vector<Node*>, Compare> minHeap;

    // Create a node for each character and push into the priority queue
    for (auto pair : freqMap) {
        minHeap.push(new Node(pair.first, pair.second));
    }

    // Iterate until tree is formed
    while (minHeap.size() > 1) {
        Node* left = minHeap.top();
        minHeap.pop();
        Node* right = minHeap.top();
        minHeap.pop();

        // Create internal node with combined frequency
        Node* newNode = new Node('$', left->freq + right->freq);
        newNode->left = left;
        newNode->right = right;

        minHeap.push(newNode);
    }

    return minHeap.top(); // root node
}

int main() {
    int n;
    cout << "Enter number of characters: ";
    cin >> n;

    unordered_map<char, int> freqMap;
    char ch;
    int freq;

    cout << "Enter characters and their frequencies:\n";
    for (int i = 0; i < n; i++) {
        cin >> ch >> freq;
        freqMap[ch] = freq;
    }

    Node* root = buildHuffmanTree(freqMap);

    cout << "\nHuffman Codes:\n";
    printCodes(root, "");

    return 0;
}
