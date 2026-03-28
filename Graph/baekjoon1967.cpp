// 백준 1967: 트리의 지름 - https://www.acmicpc.net/problem/1967
// 문제 요약 : 주어진 트리에서 가장 긴 경로(지름)를 찾는 문제
// 풀이 방법 : DFS를 사용하여 각 노드에서 가장 먼 노드를 찾고, 그 중 가장 먼 두 노드 간의 거리를 계산
// 시간 복잡도 : O(N^2) - 각 노드에 대해 DFS를 수행

#include <iostream>
#include <vector>
#include <stack>

int n = 0;

struct Edge {
    int to;
    int weight;
};

std::vector<std::vector<Edge>> tree(10001);
int dist[10001] = { -1, };

std::pair<int, int> findFartestNode(int start) {
    std::fill(dist, dist + 10001, -1);

    std::stack<std::pair<int, int>> s;
    s.push({ start, 0 });
    dist[start] = 0;

    int maxDist = 0;
    int farthestNode = start;

    while (!s.empty()) {
        auto [curr, currDist] = s.top();
        s.pop();

        if (currDist > maxDist) {
            maxDist = currDist;
            farthestNode = curr;
        }

        for (auto& edge : tree[curr]) {
            int next = edge.to;
            int nextDist = currDist + edge.weight;

            if (dist[next] == -1) {
                dist[next] = nextDist;
                s.push({ next, nextDist });
            }
        }
    }

    return { farthestNode, maxDist };
}

int solution() {
    std::cin >> n;
    for (int i = 0; i < n - 1; i++) {
        int a, b, weight;
        std::cin >> a >> b >> weight;

        tree[a].push_back({ b, weight });
        tree[b].push_back({ a, weight });
    }

    auto [nodeA, _] = findFartestNode(1);
    auto [nodeB, diameter] = findFartestNode(nodeA);

    return diameter;
}

int main()
{
    std::cout << solution();

    return 0;
}