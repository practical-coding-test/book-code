// https://www.acmicpc.net/problem/1931
#include<iostream>
#include<queue>

using namespace std;

struct Meeting {
    int start, end;

    // priority_queue에서는 먼저 끝나는 회의가 맨 위에 오도록 비교합니다.
    bool operator<(const Meeting &other) const {
        if(end != other.end) return end > other.end;
        return start > other.start;
    }
};

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    priority_queue<Meeting> info;
    for(int i = 0; i < n; ++i) {
        Meeting m;
        cin >> m.start >> m.end;
        info.push(m);
    }

    int last = -1, res = 0;
    while(!info.empty()) {
        Meeting m = info.top();
        info.pop();
        // 이전 회의가 끝난 시각부터 다음 회의를 시작할 수 있습니다.
        if(last <= m.start) {
            ++res;
            last = m.end;
        }
    }
    cout << res;

    return 0;
}
