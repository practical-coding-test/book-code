// https://www.acmicpc.net/problem/11441
#include<iostream>
#include<vector>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<int> nums(n + 1);
    for(int i = 1; i <= n; ++i) {
        cin >> nums[i];
        nums[i] += nums[i - 1];
    }

    int m; cin >> m;
    while(m--) {
        int s, e; cin >> s >> e;
        cout << nums[e] - nums[s - 1] << '\n';
    }

    return 0;
}
