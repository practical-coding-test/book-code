// https://www.acmicpc.net/problem/5373 * 삼성전자 기출문제 *
#include<iostream>
#include<string>

using namespace std;

const string color = "wyrogb";
const string mapping = "UDFBLR";
const int rotate_table[6][12] = {
    {36, 37, 38, 18, 19, 20, 45, 46, 47, 27, 28, 29}, // U
    {24, 25, 26, 42, 43, 44, 33, 34, 35, 51, 52, 53}, // D
    { 6,  7,  8, 44, 41, 38, 11, 10,  9, 45, 48, 51}, // F
    { 0,  1,  2, 47, 50, 53, 17, 16, 15, 42, 39, 36}, // B
    { 6,  3,  0, 29, 32, 35, 15, 12,  9, 24, 21, 18}, // L
    { 2,  5,  8, 20, 23, 26, 11, 14, 17, 33, 30, 27}  // R
};

void rotate_face(string &cube_flat, int face) {
    // 한 면의 3×3 칸을 시계 방향으로 회전합니다.
    int base = face * 9;
    string temp = cube_flat.substr(base, 9);
    for(int i = 0; i < 3; ++i) {
        for(int j = 0; j < 3; ++j) {
            cube_flat[base + j * 3 + 2 - i] = temp[i * 3 + j];
        }
    }
}

void rotate_12(string &cube_flat, int face) {
    // 이웃한 네 면에서 세 칸씩 가져와 다음 위치로 옮깁니다.
    const int *before = rotate_table[face];
    char temp[12];
    for(int i = 0; i < 12; ++i) temp[i] = cube_flat[before[(i + 3) % 12]];
    for(int i = 0; i < 12; ++i) cube_flat[before[i]] = temp[i];
}

void rotate(string &cube_flat, int face) {
    rotate_face(cube_flat, face);
    rotate_12(cube_flat, face);
}

int main() {
    // 빠른 입출력을 위해 사용합니다.
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    while(n--) {
        // 각 면의 색을 순서대로 9칸씩 저장합니다.
        string cube_flat;
        for(char c : color) cube_flat += string(9, c);

        int m; cin >> m;
        while(m--) {
            string command; cin >> command;
            int face = mapping.find(command[0]);
            // 반시계 방향으로 한 번 돌리는 것은 시계 방향으로 세 번 돌리는 것과 같습니다.
            int cnt = command[1] == '-' ? 3 : 1;
            for(int i = 0; i < cnt; ++i) rotate(cube_flat, face);
        }

        for(int i = 0; i < 3; ++i) cout << cube_flat.substr(i * 3, 3) << '\n';
    }

    return 0;
}
