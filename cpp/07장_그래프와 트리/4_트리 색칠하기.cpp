// https://www.acmicpc.net/problem/24230
// 경인지역 6개대학 연합 shake! 2021 C번
#include<iostream>
#include<vector>
#include<stack>
#include<utility>

using namespace std;

vector<int> color;
vector<vector<int>> adj;

int send(int node, int p) {
    // 일자 모양의 트리에서도 재귀 호출이 깊어지지 않도록 스택을 사용합니다.
    stack<pair<int, int>> st;
    st.emplace(node, p);
    int num = 0;
    while(!st.empty()) {
        auto [now, parent] = st.top();
        st.pop();

        // 부모와 같은 색이면 부모를 칠할 때 함께 칠해집니다.
        if(color[now] != 0 && color[now] != color[parent]) ++num;
        for(int child : adj[now]) {
            if(child != parent) st.emplace(child, now);
        }
    }
    return num;
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    color.resize(n + 1);
    adj.resize(n + 1);
    for(int i = 1; i <= n; ++i) cin >> color[i];
    for(int i = 1; i < n; ++i) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    cout << send(1, 0);

    return 0;
}
