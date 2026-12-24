// https://www.acmicpc.net/problem/2579
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

vector<int> stair;
// 1. Top Down
vector<vector<int>> cache;

int score_memoization(int n, int step) {
    if(n < 0) return 0;
    if(cache[step][n] != -1) return cache[step][n];
    // 한 칸씩 두 번 연속 올라가면 세 계단을 연속으로 밟게 됩니다.
    int best = score_memoization(n - 2, 2);
    if(step == 2) best = max(best, score_memoization(n - 1, 1));
    cache[step][n] = stair[n] + best;
    return cache[step][n];
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;

    cache.resize(3, vector<int>(n, -1));

    for(int num = 0; num < n; ++num) {
        int x; cin >> x;
        stair.push_back(x);
    }

    cout << score_memoization(n - 1, 2);

    return 0;
}
