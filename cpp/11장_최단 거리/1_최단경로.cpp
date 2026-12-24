// https://www.acmicpc.net/problem/1753
#include<iostream>
#include<vector>
#include<utility>
#include<queue>
#include<functional>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int v, e, k;
    cin >> v >> e >> k;

    // 도착 정점과 간선의 비용을 한 쌍으로 저장합니다.
    vector<vector<pair<int, int>>> adj(v + 1);
    for(int i = 0; i < e; ++i) {
        int a, b, w; cin >> a >> b >> w;
        adj[a].emplace_back(b, w);
    }

    const int INF = 0x3f3f3f3f;
    vector<int> dist(v + 1, INF);
    using State = pair<int, int>;
    priority_queue<State, vector<State>, greater<State>> hq;
    hq.emplace(0, k);
    dist[k] = 0;

    while(!hq.empty()) {
        auto [now_cost, now] = hq.top(); hq.pop();
        if(now_cost > dist[now]) continue;

        for(auto [next, next_cost] : adj[now]) {
            if(dist[next] > now_cost + next_cost) {
                dist[next] = now_cost + next_cost;
                hq.emplace(dist[next], next);
            }
        }
    }

    for(int i = 1; i <= v; ++i) {
        if(dist[i] == INF) cout << "INF\n";
        else cout << dist[i] << '\n';
    }

    return 0;
}
