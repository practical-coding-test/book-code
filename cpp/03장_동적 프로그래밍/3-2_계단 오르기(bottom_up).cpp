// https://www.acmicpc.net/problem/2579
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<int> stair(n);
    for(int &point : stair) cin >> point;

    // 2. Bottom Up
    // score[step][i]는 마지막에 step칸을 올라 i번 계단에 도착할 때의 최대 점수입니다.
    vector<vector<int>> score(3, vector<int>(n));
    score[1][0] = stair[0];
    score[2][0] = -1;

    // 계단이 한 칸뿐이면 두 번째 칸을 참조하지 않습니다.
    if(n > 1) {
        score[1][1] = stair[0] + stair[1];
        score[2][1] = stair[1];
    }

    for(int i = 2; i < n; ++i) {
        // 한 칸을 올라오려면 그 직전에는 두 칸을 올라야 합니다.
        score[1][i] = stair[i] + score[2][i - 1];
        score[2][i] = stair[i] + max(score[1][i - 2], score[2][i - 2]);
    }

    cout << max(score[1][n - 1], score[2][n - 1]);

    return 0;
}
