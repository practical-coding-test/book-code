// https://www.acmicpc.net/problem/20002
// 충남대학교 제 4회 생각하는 프로그래밍 대회
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<vector<int>> tree(n + 1, vector<int>(n + 1));
    for(int i = 1; i <= n; ++i) {
        for(int j = 1; j <= n; ++j) {
            cin >> tree[i][j];
            tree[i][j] += tree[i - 1][j] + tree[i][j - 1] - tree[i - 1][j - 1];
        }
    }

    // 모든 수익이 음수일 수도 있으므로 충분히 작은 값에서 시작합니다.
    int ans = -0x3f3f3f3f;
    for(int k = 1; k <= n; ++k) {
        for(int i = k; i <= n; ++i) {
            for(int j = k; j <= n; ++j) {
                int sum = tree[i][j] - tree[i - k][j] - tree[i][j - k] + tree[i - k][j - k];
                ans = max(ans, sum);
            }
        }
    }
    cout << ans;

    return 0;
}
