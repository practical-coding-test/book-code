// https://www.acmicpc.net/problem/1389
#include<iostream>
#include<vector>
#include<queue>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for(int i = 0; i < m; ++i) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> visited(n + 1), dist(n + 1);
    int answer = 0, min_kevin = 0x3f3f3f3f;
    queue<int> q;

    for(int start = 1; start <= n; ++start) {
        // 시작 번호를 방문 표시로 사용하면 매번 배열을 초기화할 필요가 없습니다.
        q.push(start);
        visited[start] = start;
        dist[start] = 0;
        int kevin = 0;

        while(!q.empty()) {
            int now = q.front(); q.pop();
            for(int next : adj[now]) {
                if(visited[next] == start) continue;
                dist[next] = dist[now] + 1;
                visited[next] = start;
                kevin += dist[next];
                q.push(next);
            }
        }

        if(min_kevin > kevin) {
            min_kevin = kevin;
            answer = start;
        }
    }
    cout << answer;

    return 0;
}
