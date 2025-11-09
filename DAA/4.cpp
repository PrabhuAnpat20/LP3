#include <iostream>
#include <bits/stdc++.h>
using namespace std;

bool isSafe(vector<string> &board, int col, int row, int n)
{
    // Check same column
    for (int i = 0; i < row; i++)
        if (board[i][col] == 'Q')
            return false;

    // Check upper-left diagonal
    for (int r = row, c = col; r >= 0 && c >= 0; r--, c--)
        if (board[r][c] == 'Q')
            return false;

    // Check upper-right diagonal
    for (int r = row, c = col; r >= 0 && c < n; r--, c++)
        if (board[r][c] == 'Q')
            return false;

    return true;
}

void solve(vector<string> &board, vector<vector<string>> &result, int row, int n)
{
    if (row == n)
    {
        result.push_back(board);
        return;
    }

    for (int col = 0; col < n; col++)
    {
        if (isSafe(board, col, row, n))
        {
            board[row][col] = 'Q';
            solve(board, result, row + 1, n);
            board[row][col] = '.';
        }
    }
}

int main()
{
    int n;
    cout << "Enter N: ";
    cin >> n;

    int fixedCol;
    cout << "Enter column (0-indexed) where first Queen is already placed: ";
    cin >> fixedCol;

    // Initialize board
    vector<string> board(n, string(n, '.'));
    vector<vector<string>> result;

    // Place first Queen
    if (fixedCol >= 0 && fixedCol < n)
    {
        board[0][fixedCol] = 'Q';
        // Start solving from second row since first is fixed
        solve(board, result, 1, n);
    }
    else
    {
        cout << "Invalid column index!" << endl;
        return 0;
    }

    // Print all possible solutions
    if (result.empty())
    {
        cout << "No solution possible with the given first Queen position." << endl;
    }
    else
    {
        for (auto const &sol : result)
        {
            for (auto const &row : sol)
                cout << row << endl;
            cout << endl;
        }
    }

    return 0;
}
