// https://www.acmicpc.net/problem/15961
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, d, k, c; cin >> n >> d >> k >> c;
    vector<int> sushi(n + k);
    for(int i = 0; i < n; ++i) cin >> sushi[i];
    // 벨트의 끝을 지나도 연속해서 볼 수 있도록 앞부분을 복사합니다.
    for(int i = 0; i < k; ++i) sushi[n + i] = sushi[i];

    vector<int> sliding_num(d + 1);
    int type_num = 0;
    for(int i = 0; i < k; ++i) {
        int sushi_num = sushi[i];
        if(sliding_num[sushi_num] == 0) ++type_num;
        ++sliding_num[sushi_num];
    }

    // 쿠폰으로 받을 초밥이 구간에 없으면 한 종류를 더 먹을 수 있습니다.
    int result = type_num + (sliding_num[c] == 0 ? 1 : 0);
    for(int i = k; i < n + k - 1; ++i) {
        int sushi_num = sushi[i], remove_num = sushi[i - k];
        if(sliding_num[sushi_num] == 0) ++type_num;
        ++sliding_num[sushi_num];

        --sliding_num[remove_num];
        if(sliding_num[remove_num] == 0) --type_num;
        result = max(result, type_num + (sliding_num[c] == 0 ? 1 : 0));
    }
    cout << result;

    return 0;
}
