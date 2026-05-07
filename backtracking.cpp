#include <iostream>
#include <vector>
using namespace std;

bool isSafe(vector<vector<int>>& board, int row, int col, int n) {
    // Check row on left side
    for (int i = 0; i < col; i++)
        if (board[row][i] == 1)
            return false;

    // Check upper diagonal
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j] == 1)
            return false;

    // Check lower diagonal
    for (int i = row, j = col; j >= 0 && i < n; i++, j--)
        if (board[i][j] == 1)
            return false;

    return true;
}

bool solveNQueens(vector<vector<int>>& board, int col, int n) {
    // Base case: All queens placed
    if (col >= n)
        return true;

    // Try placing queen in each row of this column
    for (int row = 0; row < n; row++) {
        if (isSafe(board, row, col, n)) {
            board[row][col] = 1;  // place queen

            // Recur to place rest
            if (solveNQueens(board, col + 1, n))
                return true;

            board[row][col] = 0;  // backtrack
        }
    }
    return false;  // no position worked
}

int main() {
    int n;
    cout << "Enter value of N for N-Queens: ";
    cin >> n;

    vector<vector<int>> board(n, vector<int>(n, 0));

    if (solveNQueens(board, 0, n)) {
        cout << "\nSolution:\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++)
                cout << (board[i][j] == 1 ? "Q " : ". ");
            cout << endl;
        }
    } else {
        cout << "No solution exists for N = " << n << endl;
    }

    return 0;
}
