// https://www.acmicpc.net/problem/1516
#include<iostream>
#include<vector>
#include<queue>
#include<algorithm>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<vector<int>> adj(n);
    vector<int> need_time(n), build_time(n), indegree(n);
    queue<int> q;

    for(int i = 0; i < n; ++i) {
        cin >> need_time[i];
        int need;
        while(cin >> need && need != -1) {
            // 배열에서 건물 번호는 0부터 시작합니다.
            adj[need - 1].push_back(i);
            ++indegree[i];
        }
    }

    for(int building = 0; building < n; ++building) {
        if(indegree[building] == 0) {
            q.push(building);
            build_time[building] = need_time[building];
        }
    }

    while(!q.empty()) {
        int constructed = q.front(); q.pop();
        for(int next : adj[constructed]) {
            // 선행 건물 중 가장 늦게 완성되는 건물에 맞춰 공사를 시작합니다.
            build_time[next] = max(build_time[next], build_time[constructed] + need_time[next]);
            --indegree[next];
            if(indegree[next] == 0) q.push(next);
        }
    }

    for(int t : build_time) cout << t << '\n';

    return 0;
}
