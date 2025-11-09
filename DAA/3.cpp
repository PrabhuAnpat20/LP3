#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Function to solve 0/1 Knapsack
int knapsack(int W, vector<int> wt, vector<int> val, int n)
{
    // Create DP table
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    // Build table dp[][] in bottom-up manner
    for (int i = 1; i <= n; i++)
    {
        for (int w = 1; w <= W; w++)
        {
            if (wt[i - 1] <= w)
            {
                // Option 1: Include current item
                // Option 2: Exclude current item
                dp[i][w] = max(val[i - 1] + dp[i - 1][w - wt[i - 1]], dp[i - 1][w]);
            }
            else
            {
                // Item weight more than capacity — cannot include
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    // The last cell has the answer
    return dp[n][W];
}

int main()
{
    vector<int> val = {1, 2, 5, 6};
    vector<int> wt = {2, 3, 4, 5};
    int W = 8; // Maximum weight capacity
    int n = val.size();

    cout << "Maximum value in Knapsack = " << knapsack(W, wt, val, n) << endl;

    return 0;
}
