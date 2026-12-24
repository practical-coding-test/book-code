// https://www.acmicpc.net/problem/1991
#include<iostream>
#include<string>

using namespace std;

struct Node {
    char value;
    Node *left = nullptr;
    Node *right = nullptr;
};

string preorder, inorder, postorder;

// 같은 트리를 한 번 돌면서 기록하는 시점만 달리합니다.
void travel(const Node *now) {
    if(now == nullptr) return;

    preorder += now->value;
    travel(now->left);
    inorder += now->value;
    travel(now->right);
    postorder += now->value;
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    Node tree[26];
    for(int i = 0; i < n; ++i) {
        char now, left, right;
        cin >> now >> left >> right;
        Node &node = tree[now - 'A'];
        node.value = now;
        if(left != '.') node.left = &tree[left - 'A'];
        if(right != '.') node.right = &tree[right - 'A'];
    }

    travel(&tree[0]);
    cout << preorder << '\n' << inorder << '\n' << postorder;

    return 0;
}
