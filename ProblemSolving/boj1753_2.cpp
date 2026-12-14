// 백준 1753 - 최단경로(2번째)

// 다익스트라 알고리즘 복습 차 한번 풀어볼 생각.
// 그냥 다익스트라 알고리즘 구현만 할 수 있으면 쉽게 풀리는 문제.

// 디버깅 포인트 : 무한 대기에 빠지길래 저번에 pq.pop()을 안했던게 기억이 나서 확인해봤더니 아뿔싸.. 정답이었음.

#include <vector>
#include <queue>
#include <iostream>
#include <functional>

const int INF = 200000000;

std::vector<int> djikstra(const std::vector<std::vector<std::pair<int, int>>>& graph, int start) {
    std::vector<int> dist(graph.size(), INF);
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        auto cur_info = pq.top();
        pq.pop();
        int cur_weight = cur_info.first;
        int cur_node = cur_info.second;

        if (dist[cur_node] < cur_weight) {
            continue;
        }

        for (auto [next_weight, next_node] : graph[cur_node]) {
            int w = next_weight + cur_weight;
            if (w < dist[next_node]) {
                dist[next_node] = w;
                pq.push({w, next_node});
            }
        }
    }

    return dist;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int V, E, K;

    std::cin >> V >> E >> K;

    std::vector<std::vector<std::pair<int, int>>> graph(V + 1);

    for (int i = 0; i < E; i++) {
        int u, v, w;
        std::cin >> u >> v >> w;
        graph[u].push_back({w, v});
    }

    std::vector<int> dist = djikstra(graph, K);

    for (int i = 1; i <= V; i++) {
        if (dist[i] == INF) {
            std::cout << "INF\n";
        }
        else {
            std::cout << dist[i] << '\n';
        }
    }

    return 0;
}