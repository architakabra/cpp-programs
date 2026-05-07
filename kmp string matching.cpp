#include <iostream>
#include <vector>
using namespace std;

// Function to build LPS (Longest Prefix Suffix) array
void computeLPS(const string& pattern, vector<int>& lps) {
    int m = pattern.length();
    int len = 0;  // length of previous longest prefix suffix
    lps[0] = 0;   // first value is always 0

    int i = 1;
    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

// KMP Search Algorithm
void KMPSearch(const string& text, const string& pattern) {
    int n = text.length();
    int m = pattern.length();

    vector<int> lps(m);
    computeLPS(pattern, lps);

    int i = 0; // index for text
    int j = 0; // index for pattern

    cout << "\nPattern found at positions: ";

    bool found = false;
    while (i < n) {
        if (pattern[j] == text[i]) {
            i++;
            j++;
        }

        if (j == m) {
            cout << (i - j) << " ";
            found = true;
            j = lps[j - 1]; // continue checking for next matches
        }
        else if (i < n && pattern[j] != text[i]) {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    if (!found)
        cout << "No match found!";
}

int main() {
    string text, pattern;

    cout << "Enter text: ";
    getline(cin, text);

    cout << "Enter pattern to search: ";
    getline(cin, pattern);

    KMPSearch(text, pattern);

    return 0;
}
