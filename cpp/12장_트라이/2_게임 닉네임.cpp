// https://www.acmicpc.net/problem/16934
#include<iostream>
#include<string>
#include<deque>

using namespace std;

struct TrieNode {
    int child[26] = {};
    int num = 0;
};

class Trie {
    deque<TrieNode> nodes{1};

public:
    string insert(const string &nickname) {
        int node = 0;
        string ret;
        bool is_continue = true;
        for(char ch : nickname) {
            // 처음으로 새 자식을 만드는 글자까지 별칭에 포함합니다.
            if(is_continue) ret += ch;
            int idx = ch - 'a';
            if(nodes[node].child[idx] == 0) {
                is_continue = false;
                nodes[node].child[idx] = nodes.size();
                nodes.emplace_back();
            }
            node = nodes[node].child[idx];
        }

        // 같은 닉네임이 이미 등록되었다면 이번이 몇 번째인지 덧붙입니다.
        ++nodes[node].num;
        if(nodes[node].num > 1) ret += to_string(nodes[node].num);
        return ret;
    }
};

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    Trie trie;
    for(int i = 0; i < n; ++i) {
        string nickname; cin >> nickname;
        cout << trie.insert(nickname) << '\n';
    }

    return 0;
}
