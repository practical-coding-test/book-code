// https://www.acmicpc.net/problem/1920
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int binary_search(int dest, const vector<int> &arr) {
    int start = 0, end = arr.size();
    // 탐색 범위는 start부터 end 직전까지입니다.
    while(start < end) {
        int mid = (start + end) / 2;
        int num = arr[mid];
        if(dest == num) return 1;
        if(num < dest) start = mid + 1;
        else end = mid;
    }
    return 0;
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N; cin >> N;
    vector<int> A(N);
    for(int &num : A) cin >> num;
    sort(A.begin(), A.end());

    int M; cin >> M;
    while(M--) {
        int num; cin >> num;
        cout << binary_search(num, A) << '\n';
    }

    return 0;
}
