// https://www.acmicpc.net/problem/17471
#include<iostream>
#include<vector>
#include<stack>
#include<algorithm>
#include<utility>
#include<cstdlib>

using namespace std;

int n, min_diff = 0x3f3f3f3f;
vector<int> population;
vector<bool> selected;
vector<vector<int>> adj;

// 같은 선거구 안에서 대표 구역으로부터 갈 수 있는 구역을 셉니다.
int travel(int agent, bool flag) {
    stack<int> q;
    q.push(agent);
    vector<bool> visited(n);
    visited[agent] = true;
    int ret = 0;
    while(!q.empty()) {
        int now = q.top(); q.pop();
        ++ret;
        for(int next : adj[now]) {
            if(visited[next] || selected[next] != flag) continue;
            visited[next] = true;
            q.push(next);
        }
    }
    return ret;
}

pair<int, int> choose_group_agent() {
    int g1_agent = -1, g2_agent = -1;
    for(int i = 0; i < n; ++i) {
        if(selected[i]) g1_agent = i;
        else g2_agent = i;
    }
    return {g1_agent, g2_agent};
}

bool check(int g1_agent, int g2_agent) {
    // 두 선거구 모두 비어 있지 않고, 각 구역이 서로 연결되어야 합니다.
    if(g1_agent == -1 || g2_agent == -1) return false;
    int group1_num = count(selected.begin(), selected.end(), true);
    return travel(g1_agent, true) == group1_num &&
           travel(g2_agent, false) == n - group1_num;
}

int get_diff() {
    int population1 = 0, population2 = 0;
    for(int i = 0; i < n; ++i) {
        if(selected[i]) population1 += population[i];
        else population2 += population[i];
    }
    return abs(population1 - population2);
}

void combination(int i) {
    if(i == n) {
        auto [g1_agent, g2_agent] = choose_group_agent();
        if(check(g1_agent, g2_agent)) min_diff = min(min_diff, get_diff());
        return;
    }

    selected[i] = true;
    combination(i + 1);
    selected[i] = false;
    combination(i + 1);
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    population.resize(n);
    selected.resize(n);
    adj.resize(n);
    for(int &p : population) cin >> p;
    for(int i = 0; i < n; ++i) {
        int cnt; cin >> cnt;
        while(cnt--) {
            int next; cin >> next;
            adj[i].push_back(next - 1);
        }
    }

    combination(0);
    cout << (min_diff == 0x3f3f3f3f ? -1 : min_diff);

    return 0;
}
