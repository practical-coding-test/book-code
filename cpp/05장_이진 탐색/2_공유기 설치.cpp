// https://www.acmicpc.net/problem/2110
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

// 가장 왼쪽 집부터 최소 x만큼 떨어진 집에 공유기를 설치합니다.
bool determine(const vector<int> &house, int c, int x) {
    int prev = house[0], router = 1;
    for(int h : house) {
        if(h - prev >= x) {
            ++router;
            prev = h;
            if(router == c) return true;
        }
    }
    return false;
}

int parametric_search(const vector<int> &house, int c) {
    int start = 1, end = house.back() - house.front() + 1;
    while(start < end) {
        int mid = (start + end) / 2;
        if(determine(house, c, mid)) start = mid + 1;
        else end = mid;
    }
    return start - 1;
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, c; cin >> n >> c;
    vector<int> house(n);
    for(int &h : house) cin >> h;
    sort(house.begin(), house.end());

    cout << parametric_search(house, c);

    return 0;
}
