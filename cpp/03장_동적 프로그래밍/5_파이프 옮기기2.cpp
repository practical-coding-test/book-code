// https://www.acmicpc.net/problem/17069
#include<iostream>
#include<vector>
#include<utility>

using namespace std;

int n, house[32][32];
long long pipe[3][32][32];

// 0은 가로, 1은 세로, 2는 대각선입니다.
const int di[] = {0, 1, 1};
const int dj[] = {1, 0, 1};
const vector<int> next_pipe[] = {{0, 2}, {1, 2}, {0, 1, 2}};

// 대각선으로 움직일 때는 오른쪽, 아래, 오른쪽 아래가 모두 비어 있어야 합니다.
const vector<pair<int, int>> check[] = {
    {{0, 1}}, {{1, 0}}, {{0, 1}, {1, 0}, {1, 1}}
};

bool valid_pipe(int i, int j, int p) {
    for(auto [dr, dc] : check[p]) {
        int ci = i + dr, cj = j + dc;
        if(ci >= n || cj >= n || house[ci][cj] == 1) return false;
    }
    return true;
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) cin >> house[i][j];
    }

    // pipe[p][i][j]는 끝점이 (i, j)이고 방향이 p인 경우의 수입니다.
    pipe[0][0][1] = 1;
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) {
            if(house[i][j] == 1) continue;
            for(int p = 0; p < 3; ++p) {
                for(int np : next_pipe[p]) {
                    if(!valid_pipe(i, j, np)) continue;
                    int ni = i + di[np], nj = j + dj[np];
                    pipe[np][ni][nj] += pipe[p][i][j];
                }
            }
        }
    }

    cout << pipe[0][n - 1][n - 1] + pipe[1][n - 1][n - 1] + pipe[2][n - 1][n - 1];

    return 0;
}
