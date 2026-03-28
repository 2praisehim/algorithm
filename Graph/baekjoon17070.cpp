// 백준 17070번: 파이프 옮기기 1 - https://www.acmicpc.net/problem/17070
// 문제 요약 : 주어진 격자판에서 파이프를 이동시키는 문제
// 풀이 방법 : DFS를 사용하여 모든 가능한 경로를 탐색
// 시간 복잡도 : O(3^N) - 각 칸에 대해 3가지 방향을 고려

#include <iostream>

int N = 0;
int map[16][16] = { 0, };

int count = 0;

enum class Direction {
    HORIZONTAL = 0,
    VERTICAL = 1,
    DIAGONAL = 2
};

void dfs(int x, int y, Direction dir) {
    if (x < 0 || y < 0 || x >= N || y >= N || map[x][y] == 1) {
        return;
    }

    if (dir == Direction::DIAGONAL) {
        if (map[x - 1][y] == 1 || map[x][y - 1] == 1) {
            return;
        }
    }

    if (x == N - 1 && y == N - 1) {
        count++;
        return;
    }

    if (dir == Direction::HORIZONTAL || dir == Direction::DIAGONAL) {
        dfs(x, y + 1, Direction::HORIZONTAL);
    }

    if (dir == Direction::VERTICAL || dir == Direction::DIAGONAL) {
        dfs(x + 1, y, Direction::VERTICAL);
    }

    dfs(x + 1, y + 1, Direction::DIAGONAL);
}

int solution() {
    std::cin >> N;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            std::cin >> map[i][j];
        }
    }

    dfs(0, 1, Direction::HORIZONTAL);

    return count;
}

int main()
{
    std::cout << solution();

    return 0;
}