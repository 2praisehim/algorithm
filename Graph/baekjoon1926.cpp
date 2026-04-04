// 백준 1926: 그림 - https://www.acmicpc.net/problem/1926
// 문제 요약 : 주어진 격자판에서 1로 이루어진 연결 요소의 개수와 최대 크기를 구하는 문제
// 풀이 방법 : BFS를 사용하여 각 연결 요소를 탐색
// 시간 복잡도 : O(N*M) - 각 칸을 한 번씩만 방문

#include <iostream>
#include <queue>

using namespace std;

int N, M;
int map[501][501] = { 0, };
bool visited[501][501] = { false, };

int dx[4] = { 0, -1, 0, 1 }; // 대각선은 떨어진 그림 : 4방향
int dy[4] = { -1, 0, 1, 0 };

int bfs(int start_x, int start_y)
{
	int size = 1; // size of paint
	queue<pair<int, int>> q;

	visited[start_x][start_y] = true;
	q.push({ start_x, start_y });

	while (!q.empty())
	{
		int x = q.front().first;
		int y = q.front().second;

		q.pop();

		for (int i = 0; i < 4; i++)
		{
			int nx = x + dx[i];
			int ny = y + dy[i];

			if (nx < 0 || ny < 0 || nx > N || ny > M)
			{
				continue;
			}

			if (visited[nx][ny] == false && map[nx][ny] == 1)
			{
				visited[nx][ny] = true;
				q.push({ nx, ny });

				size++;
			}
		}
	}

	return size;
}

int main()
{
	int answer = 0; // count of paint
	int maxPaint = 0;

	cin >> N >> M;

	for (int i = 0; i < N; i++)
	{
		for (int j = 0; j < M; j++)
		{
			cin >> map[i][j];
		}
	}

	for (int i = 0; i < N; i++)
	{
		for (int j = 0; j < M; j++)
		{
			if (visited[i][j] == false && map[i][j] == 1)
			{
				maxPaint = max(maxPaint, bfs(i, j));
				answer++;
			}
		}
	}

	cout << answer << '\n' << maxPaint;

	return 0;
}