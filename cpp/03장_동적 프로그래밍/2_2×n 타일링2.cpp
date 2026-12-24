// https://www.acmicpc.net/problem/11727
#include<iostream>
#include<vector>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;

    // 두 열을 한꺼번에 채우는 방법은 가로 타일 두 개와 2×2 타일 한 개입니다.
    vector<int> tiles(n + 1);
    tiles[0] = tiles[1] = 1;
    for(int i = 2; i <= n; ++i)
        tiles[i] = (tiles[i - 1] + tiles[i - 2] * 2) % 10007;

    cout << tiles[n];

    return 0;
}
