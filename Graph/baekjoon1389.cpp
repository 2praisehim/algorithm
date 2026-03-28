// 백준 1389번: 케빈 베이컨의 6단계 법칙 - https://www.acmicpc.net/problem/1389
// 문제 요약 : 주어진 사람들의 친구 관계를 이용하여 각 사람의 케빈 베이컨 수를 계산하고, 가장 작은 케빈 베이컨 수를 가진 사람을 찾는 문제
// 풀이 방법 : BFS를 사용하여 각 사람의 케빈 베이컨 수를 계산
// 시간 복잡도 : O(N^2) - 각 사람에 대해 BFS를 수행

#include <iostream>
#include <queue> // bfs

int N = 0;
int M = 0;

bool user[101][101] = { 0 };
bool visited[101] = { false, };

const int INF = 1e9;

std::queue<int> q{};

int bfs(int startX) {
    std::fill(visited, visited + 101, false);
    std::queue<int> q;
    std::vector<int> dist(N + 1, INF);

    visited[startX] = true;
    dist[startX] = 0;
    q.push(startX);

    while (!q.empty()) {
        int x = q.front(); q.pop();
        for (int i = 1; i <= N; i++) {
            if (visited[i] == false && user[x][i] == true) {
                visited[i] = true;
                dist[i] = dist[x] + 1;
                q.push(i);
            }
        }
    }

    int sum = 0;
    for (int i = 1; i <= N; i++) {
        if (dist[i] != INF) {
            sum += dist[i];
        }
    }

    return sum;
}

int solution() {
    std::cin >> N >> M;

    for (int i = 0; i < M; i++) {
        int a = 0;
        int b = 0;
        std::cin >> a >> b;

        user[a][b] = true;
        user[b][a] = true;
    }

    int bestPerson = 1;
    int bestSum = INF;

    for (int i = 1; i <= N; i++) {
        int relationSum = bfs(i);
        if (relationSum < bestSum) {
            bestSum = relationSum;
            bestPerson = i;
        }
    }

    return bestPerson;
}

int main()
{
    std::cout << solution();

    return 0;
}