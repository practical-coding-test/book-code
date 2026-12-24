// https://www.acmicpc.net/problem/1992
#include<iostream>
#include<vector>
#include<string>

using namespace std;

vector<string> quad;

string quad_tree(int i, int j, int n) {
    int quad_sum = 0;
    for(int r = i; r < i + n; ++r) {
        for(int c = j; c < j + n; ++c) quad_sum += quad[r][c] - '0';
    }

    if(quad_sum == n * n) return "1";
    if(quad_sum == 0) return "0";

    // 0과 1이 섞여 있으면 왼쪽 위, 오른쪽 위, 왼쪽 아래, 오른쪽 아래 순서로 나눕니다.
    int half = n / 2;
    return "(" + quad_tree(i, j, half) + quad_tree(i, j + half, half)
               + quad_tree(i + half, j, half) + quad_tree(i + half, j + half, half) + ")";
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    quad.resize(n);
    for(string &row : quad) cin >> row;

    cout << quad_tree(0, 0, n);

    return 0;
}
