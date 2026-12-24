// https://www.acmicpc.net/problem/2263
#include<iostream>
#include<vector>
#include<stack>
#include<tuple>

using namespace std;

struct Node {
    int left = 0;
    int right = 0;
};

vector<Node> tree;
vector<int> position, post_order;

int make_tree(int left, int right) {
    // 깊은 트리도 처리할 수 있도록 재귀 호출 대신 중위 순회 구간과 부모를 저장합니다.
    stack<tuple<int, int, int>> st;
    st.emplace(left, right, 0);
    int index = post_order.size();

    while(!st.empty()) {
        auto [l, r, parent] = st.top(); st.pop();
        if(l >= r) continue;

        // 후위 순회를 뒤에서 읽으면 루트, 오른쪽 부분 트리, 왼쪽 부분 트리 순서입니다.
        int root = post_order[--index];
        int root_position = position[root];
        if(parent != 0) {
            if(root_position < position[parent]) tree[parent].left = root;
            else tree[parent].right = root;
        }

        // 오른쪽 구간을 먼저 꺼내도록 왼쪽 구간부터 넣습니다.
        st.emplace(l, root_position, root);
        st.emplace(root_position + 1, r, root);
    }
    return post_order.back();
}

void pre_order(int root) {
    stack<int> st;
    st.push(root);
    while(!st.empty()) {
        int node = st.top(); st.pop();
        cout << node << ' ';
        if(tree[node].right) st.push(tree[node].right);
        if(tree[node].left) st.push(tree[node].left);
    }
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    tree.resize(n + 1);
    position.resize(n + 1);
    post_order.resize(n);

    for(int i = 0; i < n; ++i) {
        int value; cin >> value;
        position[value] = i;
    }
    for(int &value : post_order) cin >> value;

    pre_order(make_tree(0, n));

    return 0;
}
