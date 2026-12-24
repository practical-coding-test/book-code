// https://www.acmicpc.net/problem/11404
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    const int INF = 100 * 100000;
    vector<vector<int>> cost(n + 1, vector<int>(n + 1, INF));
    for(int city = 1; city <= n; ++city) cost[city][city] = 0;

    for(int i = 0; i < m; ++i) {
        int a, b, c; cin >> a >> b >> c;
        cost[a][b] = min(cost[a][b], c);
    }

    for(int mid = 1; mid <= n; ++mid) {
        for(int start = 1; start <= n; ++start) {
            for(int end = 1; end <= n; ++end) {
                cost[start][end] = min(cost[start][mid] + cost[mid][end], cost[start][end]);
            }
        }
    }

    for(int start = 1; start <= n; ++start) {
        for(int end = 1; end <= n; ++end) {
            int c = cost[start][end] == INF ? 0 : cost[start][end];
            cout << c << ' ';
        }
        cout << '\n';
    }

    return 0;
}
