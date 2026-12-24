// https://www.acmicpc.net/problem/2613
#include<iostream>
#include<vector>
#include<algorithm>
#include<numeric>
#include<utility>

using namespace std;

// 각 그룹의 합이 dest 이하가 되도록 왼쪽부터 묶습니다.
pair<bool, vector<int>> determine(const vector<int> &bead, int dest, int m) {
    int bead_sum = 0, num = 0;
    vector<int> bead_num;
    for(int b : bead) {
        if(bead_sum + b > dest) {
            bead_num.push_back(num);
            if((int)bead_num.size() == m) return {false, {}};
            bead_sum = 0;
            num = 0;
        }
        ++num;
        bead_sum += b;
    }
    bead_num.push_back(num);
    return {true, bead_num};
}

pair<int, vector<int>> parametric_search(int m, const vector<int> &bead) {
    int start = *max_element(bead.begin(), bead.end());
    int end = accumulate(bead.begin(), bead.end(), 0) + 1;
    vector<int> bead_num;
    while(start < end) {
        int mid = (start + end) / 2;
        auto [result, groups] = determine(bead, mid, m);
        if(!result) start = mid + 1;
        else {
            end = mid;
            bead_num = groups;
        }
    }
    return {start, bead_num};
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<int> bead(n);
    for(int &b : bead) cin >> b;

    auto [result, bead_num] = parametric_search(m, bead);
    int need = m - (int)bead_num.size();
    vector<int> new_bead_num;

    // 그룹이 부족하면 앞에서부터 구슬을 하나씩 떼어 새 그룹을 만듭니다.
    for(int b : bead_num) {
        while(need > 0 && b > 1) {
            new_bead_num.push_back(1);
            --b;
            --need;
        }
        new_bead_num.push_back(b);
    }

    cout << result << '\n';
    for(int b : new_bead_num) cout << b << ' ';

    return 0;
}
