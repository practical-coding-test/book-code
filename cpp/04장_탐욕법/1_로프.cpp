// https://www.acmicpc.net/problem/2217
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<int> ropes(n);
    for(int &rope : ropes) cin >> rope;

    sort(ropes.rbegin(), ropes.rend());
    int res = 0;
    for(int i = 0; i < n; ++i) {
        // 강한 로프부터 i + 1개를 고르면 가장 약한 로프의 한도가 ropes[i]입니다.
        res = max(res, (i + 1) * ropes[i]);
    }
    cout << res;

    return 0;
}
