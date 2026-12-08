#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

long long maxSumOfSquares(const vector<int>& arr, int k) {
    int n = arr.size();
    int totalMasks = 1 << n;
    
    vector<long long> subsetSumSq(totalMasks, 0);
    for (int mask = 1; mask < totalMasks; ++mask) {
        long long currentSum = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                currentSum += arr[i];
            }
        }
        subsetSumSq[mask] = currentSum * currentSum;
    }

    vector<vector<long long>> dp(k + 1, vector<long long>(totalMasks, -1));
    dp[0][0] = 0;

    for (int i = 1; i <= k; ++i) {
        for (int mask = 0; mask < totalMasks; ++mask) {
            for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {
                if (dp[i - 1][mask ^ sub] != -1) {
                    dp[i][mask] = max(dp[i][mask], dp[i - 1][mask ^ sub] + subsetSumSq[sub]);
                }
            }
        }
    }

    long long ans = 0;
    for (int mask = 0; mask < totalMasks; ++mask) {
        ans = max(ans, dp[k][mask]);
    }
    return ans;
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> arr(n);
    for (int i = 0; i < n; ++i) {
        cin >> arr[i];
    }

    cout << maxSumOfSquares(arr, k) << endl;
    return 0;
}
