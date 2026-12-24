// https://www.acmicpc.net/problem/2109
// ICPC > SEERC 2003 D번
#include<iostream>
#include<vector>
#include<queue>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<vector<int>> lectures(10001);
    for(int i = 0; i < n; ++i) {
        int p, d; cin >> p >> d;
        lectures[d].push_back(p);
    }

    // 마지막 날부터 거꾸로 보며 아직 기한이 지나지 않은 강의 중 가장 비싼 강의를 고릅니다.
    priority_queue<int> hq;
    long long res = 0;
    for(int d = 10000; d >= 1; --d) {
        for(int p : lectures[d]) hq.push(p);
        if(!hq.empty()) {
            res += hq.top();
            hq.pop();
        }
    }
    cout << res;

    return 0;
}
