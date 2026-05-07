#include <iostream>
#include <vector>
using namespace std;

// Extended Euclidean Algorithm to find modular inverse
int extendedGCD(int a, int b, int &x, int &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int gcd = extendedGCD(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return gcd;
}

// Function to compute modular inverse of a modulo m
int modInverse(int a, int m) {
    int x, y;
    int g = extendedGCD(a, m, x, y);
    if (g != 1) {
        cout << "Inverse doesn't exist!" << endl;
        return -1;
    }
    return (x % m + m) % m;
}

// Chinese Remainder Theorem solver
int chineseRemainder(const vector<int>& a, const vector<int>& n) {
    int k = a.size();
    long long N = 1;

    // Step 1: Compute product of all moduli
    for (int i = 0; i < k; i++) {
        N *= n[i];
    }

    long long result = 0;

    // Step 2: Compute the solution
    for (int i = 0; i < k; i++) {
        long long Ni = N / n[i];            // N / n_i
        long long inv = modInverse(Ni % n[i], n[i]); // modular inverse of Ni mod n_i

        result = result + (long long)a[i] * Ni * inv;
    }

    return result % N;
}

int main() {
    int k;
    cout << "Enter number of congruences: ";
    cin >> k;

    vector<int> a(k), n(k);

    cout << "Enter the values of a[i] and n[i] for each congruence:\n";
    cout << "Format: a n\n";

    for (int i = 0; i < k; i++) {
        cin >> a[i] >> n[i];
    }

    int solution = chineseRemainder(a, n);

    cout << "\nSolution (x): " << solution << endl;

    return 0;
}
