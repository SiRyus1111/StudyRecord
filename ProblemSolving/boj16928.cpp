// 백준 16928 - 뱀과 사다리 게임

// 그래프를 어떻게 만들어야할까? 느낌의 그래프 문제이다.
// 근데 나 이거랑 비슷한 문제 풀어봤었거든.
// 술래잡기였나? 그 무슨 2*i / i-1 / i+1로만 이동할 수 있고 그런..
// 그 문제를 바탕으로 풀면 될듯?
// 근데 여기서는 i+1 ~ i+6의 다음 간선이 있고, 추가적으로 i+-n의 뱀과 사다리가 있는거지.

#include <vector>
#include <iostream>
#include <queue>

std::vector<int> moves = {1, 2, 3, 4, 5, 6};

int BFS(std::vector<std::pair<int, int>> edges) {
    std::vector<int> visited(101, -1);
    std::queue<int> q;

    visited[1] = 0;
    q.push(1);

    while (!q.empty()) {
        int cur_node = q.front();
        q.pop();

        for (int move : moves) {
            int next_node = cur_node + move;
            for (auto& edge : edges) {
                if (edge.first == next_node) {
                    next_node = edge.second;
                    break;
                }
            }

            if (next_node <= 100 && visited[next_node] == -1) {
                visited[next_node] = visited[cur_node] + 1;
                q.push(next_node);
            }
        }
    }

    return visited[100];
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int N, M;

    std::cin >> N >> M;
    int total_edges = N + M;

    std::vector<std::pair<int, int>> edges(total_edges);

    for (int i = 0; i < total_edges; i++) {
        int x, y;
        std::cin >> x >> y;
        edges[i] = {x, y};
    }

    int count = BFS(edges);

    std::cout << count << '\n';

    return 0;
}