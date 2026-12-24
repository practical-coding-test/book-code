// https://www.acmicpc.net/problem/2252
#include<iostream>
#include<vector>
#include<queue>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<int> indegree(n + 1);
    vector<vector<int>> adj(n + 1);
    queue<int> q;

    for(int i = 0; i < m; ++i) {
        int front, rear; cin >> front >> rear;
        // 앞사람에서 뒷사람으로 간선을 추가하고 뒷사람의 진입 차수를 증가시킵니다.
        adj[front].push_back(rear);
        ++indegree[rear];
    }

    for(int i = 1; i <= n; ++i) {
        if(indegree[i] == 0) q.push(i);
    }

    while(!q.empty()) {
        int student = q.front(); q.pop();
        cout << student << ' ';

        for(int next : adj[student]) {
            // 앞에 서야 할 학생을 모두 출력했다면 큐에 넣습니다.
            --indegree[next];
            if(indegree[next] == 0) q.push(next);
        }
    }

    return 0;
}
