// https://www.acmicpc.net/problem/23289 * 삼성전자 기출문제 *
#include<iostream>
#include<vector>
#include<queue>
#include<tuple>
#include<utility>

using namespace std;

// 상, 우, 하, 좌 순서로 방향을 관리합니다.
const int conv[] = {0, 1, 3, 0, 2};
const int dr[] = {-1, 0, 1, 0};
const int dc[] = {0, 1, 0, -1};

int n, m, k;
int temperature[20][20], wall[20][20], visited[20][20];
int offset;
vector<tuple<int, int, int>> heaters;
vector<pair<int, int>> check;

bool is_end(int chocolate) {
    if(chocolate > 100) return true;
    for(auto [r, c] : check) {
        if(temperature[r][c] < k) return false;
    }
    return true;
}

void cold() {
    for(int i = 0; i < n; ++i) {
        if(temperature[i][0]) --temperature[i][0];
        if(temperature[i][m - 1]) --temperature[i][m - 1];
    }
    // 네 모서리는 이미 온도를 낮췄습니다.
    for(int j = 1; j < m - 1; ++j) {
        if(temperature[0][j]) --temperature[0][j];
        if(temperature[n - 1][j]) --temperature[n - 1][j];
    }
}

void adjust_temp() {
    int diff[20][20] = {};
    for(int r = 0; r < n; ++r) {
        for(int c = 0; c < m; ++c) {
            for(int d = 0; d < 4; ++d) {
                if(wall[r][c] & (1 << d)) continue;
                int nr = r + dr[d], nc = c + dc[d];
                if(temperature[r][c] <= temperature[nr][nc]) continue;
                int v = (temperature[r][c] - temperature[nr][nc]) / 4;
                diff[nr][nc] += v;
                diff[r][c] -= v;
            }
        }
    }
    // 모든 칸의 온도 변화를 한꺼번에 반영합니다.
    for(int r = 0; r < n; ++r) {
        for(int c = 0; c < m; ++c) temperature[r][c] += diff[r][c];
    }
}

void hot_wind(int start_r, int start_c, int d) {
    // 한 온풍기에서 나온 바람은 같은 칸에 한 번만 더합니다.
    ++offset;
    queue<tuple<int, int, int>> q;
    q.emplace(start_r, start_c, 5);
    visited[start_r][start_c] = offset;

    while(!q.empty()) {
        auto [r, c, t] = q.front();
        q.pop();
        temperature[r][c] += t;
        if(t == 1) continue;

        // 직진하거나, 옆으로 한 칸 이동한 뒤 앞으로 진행합니다.
        for(int nextd : {d, (d + 3) % 4, (d + 1) % 4}) {
            int nr = r, nc = c;
            if(nextd != d) {
                if(wall[r][c] & (1 << nextd)) continue;
                nr += dr[nextd];
                nc += dc[nextd];
            }
            if(wall[nr][nc] & (1 << d)) continue;
            nr += dr[d];
            nc += dc[d];
            if(visited[nr][nc] == offset) continue;
            visited[nr][nc] = offset;
            q.emplace(nr, nc, t - 1);
        }
    }
}

void simulate() {
    for(auto [r, c, d] : heaters) hot_wind(r, c, d);
    adjust_temp();
    cold();
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> k;

    // 방의 테두리도 벽으로 표시하면 바람이 밖으로 나가지 않습니다.
    for(int j = 0; j < m; ++j) {
        wall[0][j] |= 1 << 0;
        wall[n - 1][j] |= 1 << 2;
    }
    for(int i = 0; i < n; ++i) {
        wall[i][0] |= 1 << 3;
        wall[i][m - 1] |= 1 << 1;
    }

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            int v; cin >> v;
            if(v == 5) check.emplace_back(i, j);
            else if(v != 0) {
                int d = conv[v];
                // 바람이 처음 도착하는 칸과 방향을 저장합니다.
                heaters.emplace_back(i + dr[d], j + dc[d], d);
            }
        }
    }

    int w; cin >> w;
    while(w--) {
        int r, c, d;
        cin >> r >> c >> d;
        --r; --c;
        // 벽을 사이에 둔 두 칸에 각각 반대 방향을 표시합니다.
        wall[r][c] |= 1 << d;
        wall[r + dr[d]][c + dc[d]] |= 1 << (d + 2);
    }

    int chocolate = 0;
    while(!is_end(chocolate)) {
        simulate();
        ++chocolate;
    }
    cout << chocolate;

    return 0;
}
