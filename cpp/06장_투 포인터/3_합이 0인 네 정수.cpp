// https://www.acmicpc.net/problem/7453
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<int> A(n), B(n), C(n), D(n);
    for(int i = 0; i < n; ++i) cin >> A[i] >> B[i] >> C[i] >> D[i];

    vector<int> AB(n * n), CD(n * n);
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) {
            AB[i * n + j] = A[i] + B[j];
            CD[i * n + j] = C[i] + D[j];
        }
    }
    sort(AB.begin(), AB.end());
    sort(CD.begin(), CD.end());

    int i = 0, j = n * n - 1;
    long long result = 0;
    while(i < n * n && j >= 0) {
        long long sum = (long long)AB[i] + CD[j];
        if(sum == 0) {
            // 같은 값이 연속된 두 구간의 길이를 곱하면 가능한 조합의 수가 됩니다.
            int store_i = i, store_j = j;
            while(i < n * n && AB[store_i] == AB[i]) ++i;
            while(j >= 0 && CD[store_j] == CD[j]) --j;
            result += (long long)(i - store_i) * (store_j - j);
        }
        else if(sum < 0) ++i;
        else --j;
    }
    cout << result;

    return 0;
}
