#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;

    if (n <= 1) {
        cout << 1 << endl;
        return 0;
    }

    int target = n - 1;
    vector<unsigned long long> dp(target + 1, 0);
    dp[0] = 1;

    for (int i = 1; i <= target; ++i) {
        for (int j = 0; j < i; ++j) {
            dp[i] += dp[j] * dp[i - 1 - j];
        }
    }

    cout << dp[target] << endl;
    return 0;
}
