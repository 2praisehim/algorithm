// 백준 1976: 여행 경로 - https://www.acmicpc.net/problem/1976
// 문제 요약 : 주어진 도시 간의 연결 정보를 바탕으로 여행 경로가 가능한지 확인하는 문제
// 풀이 방법 : DFS를 사용하여 첫 번째 도시에서 시작하여 연결된 도시들을 방문한 후, 여행 계획에 있는 모든 도시가 방문되었는지 확인
// 시간 복잡도 : O(N^2) - 그래프를 인접 행렬로 표현하고 DFS를 수행하는 데 필요한 시간

#include <iostream>
#include <vector>
#include <stack>

using namespace std;

int N, M;
vector<vector<int>> graph(201);
vector<int> plan;

void dfs(int node, vector<bool>& visited) {
    stack<int> s;
    s.push(node);
    visited[node] = true;

    while (!s.empty()) {
        int x = s.top();
        s.pop();

        for (int nx : graph[x]) {
            if (!visited[nx]) {
                visited[nx] = true;
                s.push(nx);
            }
        }
    }
}

string solution() {
    cin >> N >> M;

    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            int a;
            cin >> a;
            if (a == 1) {
                graph[i].push_back(j);
            }
        }
    }

    plan.resize(M);
    for (int i = 0; i < M; i++) {
        cin >> plan[i];
    }

    // 첫번째 도시 dfs로 방문
    vector<bool> visited(N + 1, false);
    dfs(plan[0], visited);

    // 모든 여행 도시가 같은 컴포넌트인지 확인
    for (int city : plan) {
        if (!visited[city]) {
            return "NO";
        }
    }

    return "YES";
}

int main() {
    cout << solution();
    return 0;
}