// https://www.acmicpc.net/problem/14426
#include<iostream>
#include<string>
#include<deque>

using namespace std;

struct TrieNode {
    int child[26] = {};
};

class Trie {
    // 루트의 번호는 0이고, child에 저장된 0은 자식이 없다는 뜻입니다.
    deque<TrieNode> nodes{1};

public:
    void insert(const string &word) {
        int node = 0;
        for(char ch : word) {
            int idx = ch - 'a';
            if(nodes[node].child[idx] == 0) {
                nodes[node].child[idx] = nodes.size();
                nodes.emplace_back();
            }
            node = nodes[node].child[idx];
        }
    }

    bool find_prefix(const string &prefix) const {
        int node = 0;
        for(char ch : prefix) {
            int idx = ch - 'a';
            if(nodes[node].child[idx] == 0) return false;
            node = nodes[node].child[idx];
        }
        return true;
    }
};

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    Trie trie;
    for(int i = 0; i < n; ++i) {
        string word; cin >> word;
        trie.insert(word);
    }

    int answer = 0;
    for(int i = 0; i < m; ++i) {
        string prefix; cin >> prefix;
        if(trie.find_prefix(prefix)) ++answer;
    }
    cout << answer;

    return 0;
}
