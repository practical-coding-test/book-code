// https://www.acmicpc.net/problem/2748
#include<iostream>
#include<vector>

using namespace std;

// 메모이제이션
// 90번째 피보나치 수까지 저장하려면 long long이 필요합니다.
vector<long long> cache(91, -1);

long long fibonacci_memoization(int n) {
    if(cache[n] != -1) return cache[n];
    if(n == 0) return 0;
    if(n == 1) return 1;
    cache[n] = fibonacci_memoization(n - 1) + fibonacci_memoization(n - 2);
    return cache[n];
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    cout << fibonacci_memoization(n);

    return 0;
}
