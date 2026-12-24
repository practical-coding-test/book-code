// https://www.acmicpc.net/problem/1915
#include<iostream>
#include<vector>
#include<string>
#include<algorithm>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;

    // 첫 행과 첫 열을 0으로 채워 경계에서도 위와 왼쪽을 참조할 수 있게 합니다.
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    vector<string> arr(n + 1, string(m + 1, '0'));
    for(int i = 1; i <= n; ++i) {
        string row; cin >> row;
        arr[i] = '0' + row;
    }

    int res = 0;
    for(int i = 1; i <= n; ++i) {
        for(int j = 1; j <= m; ++j) {
            if(arr[i][j] == '0') continue;
            int len = min(dp[i - 1][j], dp[i][j - 1]);
            // 왼쪽 위 모서리도 1이면 한 변을 한 칸 더 늘릴 수 있습니다.
            dp[i][j] = len + (arr[i - len][j - len] == '1' ? 1 : 0);
            res = max(res, dp[i][j] * dp[i][j]);
        }
    }
    cout << res;

    return 0;
}
