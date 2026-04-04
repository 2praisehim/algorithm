// 백준 16928: 뱀과 사다리 - https://www.acmicpc.net/problem/16928
// 문제 요약 : 주어진 보드에서 뱀과 사다리를 이용하여 주사위를 통해 이동하는 문제
// 풀이 방법 : BFS를 사용하여 최단 거리를 찾음
// 시간 복잡도 : O(N) - 각 칸에 대해 최대 6칸 이동 가능하므로 BFS를 통해 최단 거리를 계산하는 데 필요한 시간

#include <iostream>
#include <queue>

using namespace std;

int solution() {
	int N, M;

	cin >> N >> M;

	vector<int> map(101, 0);

	for (int i = 0; i < N + M; i++)
	{
		int a = 0;
		int b = 0;

		cin >> a >> b;
		map[a] = b;
	}

	vector<int> dist(101, -1);
	queue<int> q{};

	dist[1] = 0;
	q.push(1);

	while (!q.empty()) {
		int cur = q.front();
		q.pop();

		if (cur == 100)
			break;

		for (int dice = 1; dice <= 6; dice++) {
			int next = cur + dice;

			if (next > 100)
				continue;

			if (map[next] != 0) {
				next = map[next];
			}

			if (dist[next] == -1) {
				dist[next] = dist[cur] + 1;
				q.push(next);
			}
		}
	}

	return dist[100];
}

int main()
{
	cout << solution();

	return 0;
}