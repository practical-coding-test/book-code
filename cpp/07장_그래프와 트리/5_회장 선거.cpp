// https://www.acmicpc.net/problem/2533
#include<iostream>
#include<vector>
#include<stack>
#include<algorithm>

using namespace std;

vector<vector<int>> adj;

int get_min_supporter(int n) {
    // 재귀 호출 대신 스택에 방문할 부서를 넣고, 부모를 먼저 기록합니다.
    vector<int> parent(n + 1), order;
    stack<int> st;
    st.push(1);
    while(!st.empty()) {
        int now = st.top(); st.pop();
        order.push_back(now);
        for(int child : adj[now]) {
            if(child == parent[now]) continue;
            parent[child] = now;
            st.push(child);
        }
    }

    // supporter[0]은 지지자를 보내지 않는 경우, supporter[1]은 보내는 경우입니다.
    vector<vector<int>> supporter(2, vector<int>(n + 1));
    // 방문 순서를 거꾸로 따라가면 자식 부서의 최솟값을 먼저 구할 수 있습니다.
    for(int i = n - 1; i >= 0; --i) {
        int now = order[i];
        supporter[1][now] = 1;
        for(int child : adj[now]) {
            if(child == parent[now]) continue;
            // 현재 부서에 보내지 않았다면 모든 자식 부서에 보내야 합니다.
            supporter[0][now] += supporter[1][child];
            supporter[1][now] += min(supporter[0][child], supporter[1][child]);
        }
    }
    return min(supporter[0][1], supporter[1][1]);
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    adj.resize(n + 1);
    for(int i = 1; i < n; ++i) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    cout << get_min_supporter(n);

    return 0;
}
