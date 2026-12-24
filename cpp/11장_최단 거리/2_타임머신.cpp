// https://www.acmicpc.net/problem/11657
#include<iostream>
#include<vector>
#include<tuple>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    // 음수 사이클을 따라가면 누적 시간이 int의 범위를 벗어날 수 있습니다.
    const long long INF = 500LL * 6000 * 10000;
    vector<tuple<int, int, int>> edges;
    vector<long long> arrival_time(n + 1, INF);
    arrival_time[1] = 0;

    for(int i = 0; i < m; ++i) {
        int a, b, c; cin >> a >> b >> c;
        edges.emplace_back(a, b, c);
    }

    bool infinite_time_travel = false;
    for(int count = 0; count < n; ++count) {
        for(auto [a, b, time] : edges) {
            if(arrival_time[a] == INF) continue;
            if(arrival_time[a] + time < arrival_time[b]) {
                // n번째에도 시간이 줄어들면 1번 도시에서 갈 수 있는 음수 사이클이 있습니다.
                if(count == n - 1) infinite_time_travel = true;
                arrival_time[b] = arrival_time[a] + time;
            }
        }
    }

    if(infinite_time_travel) cout << -1 << '\n';
    else {
        for(int city = 2; city <= n; ++city) {
            cout << (arrival_time[city] == INF ? -1 : arrival_time[city]) << '\n';
        }
    }

    return 0;
}
