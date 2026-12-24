// https://www.acmicpc.net/problem/14927
// 2017 홍익대학교 컴퓨터공학과 코딩대회
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int n;
vector<vector<int>> bulb;
const int di[] = {0, -1, 0, 1, 0};
const int dj[] = {0, 0, 1, 0, -1};

void press(int i, int j) {
    // 자신과 상하좌우에 있는 전구의 상태를 바꿉니다.
    for(int d = 0; d < 5; ++d) {
        int ni = i + di[d], nj = j + dj[d];
        if(0 <= ni && ni < n && 0 <= nj && nj < n) bulb[ni][nj] ^= 1;
    }
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    vector<vector<int>> bulb_init(n, vector<int>(n));
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) cin >> bulb_init[i][j];
    }

    int min_count = 0x3f3f3f3f;
    // 첫 줄에서 누를 전구를 비트로 나타내어 모든 경우를 확인합니다.
    for(int push = 0; push < (1 << n); ++push) {
        int count = 0;
        bulb = bulb_init;
        for(int j = 0; j < n; ++j) {
            if(push & (1 << j)) {
                press(0, j);
                ++count;
            }
        }

        // 위쪽 전구가 켜져 있다면 바로 아래 버튼을 눌러야 합니다.
        for(int i = 1; i < n; ++i) {
            for(int j = 0; j < n; ++j) {
                if(bulb[i - 1][j]) {
                    press(i, j);
                    ++count;
                }
            }
        }

        // 앞의 줄은 이미 모두 꺼졌으므로 마지막 줄만 확인합니다.
        if(find(bulb.back().begin(), bulb.back().end(), 1) == bulb.back().end()) {
            min_count = min(min_count, count);
        }
    }
    cout << (min_count == 0x3f3f3f3f ? -1 : min_count);

    return 0;
}
