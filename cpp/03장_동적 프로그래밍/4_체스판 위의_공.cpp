// https://www.acmicpc.net/problem/16957
#include<iostream>
#include<vector>
#include<utility>
#include<algorithm>

using namespace std;

const int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<vector<int>> arr(n, vector<int>(m));
    // 체스판에 적힌 수는 0부터 300,000까지이고 서로 다릅니다.
    vector<pair<int, int>> position(300001);
    vector<int> ball(300001, 1);
    vector<int> nums;

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            cin >> arr[i][j];
            position[arr[i][j]] = {i, j};
            nums.push_back(arr[i][j]);
        }
    }

    // 큰 수부터 처리해야 위에서 굴러온 공도 함께 옮길 수 있습니다.
    sort(nums.rbegin(), nums.rend());
    for(int num : nums) {
        auto [r, c] = position[num];
        int next = num;
        for(int d = 0; d < 8; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if(0 <= nr && nr < n && 0 <= nc && nc < m) {
                next = min(next, arr[nr][nc]);
            }
        }

        // 주변 여덟 칸 중 더 작은 수가 없으면 공은 이 칸에 남습니다.
        if(next != num) {
            ball[next] += ball[num];
            ball[num] = 0;
        }
    }

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) cout << ball[arr[i][j]] << ' ';
        cout << '\n';
    }

    return 0;
}
