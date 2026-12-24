// https://www.acmicpc.net/problem/2003
#include<iostream>
#include<vector>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<int> nums(n);
    for(int &num : nums) cin >> num;

    int s = 0, e = 0;
    int number_sum = 0, result = 0;
    // e가 끝까지 도달한 뒤에도 왼쪽 원소를 빼며 남은 구간을 검사합니다.
    while(e < n || s < e) {
        if(e < n && number_sum < m) {
            number_sum += nums[e];
            ++e;
        }
        else {
            number_sum -= nums[s];
            ++s;
        }
        if(number_sum == m) ++result;
    }
    cout << result;

    return 0;
}
