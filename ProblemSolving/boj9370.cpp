// 백준 9370 - 미확인 도착지

// 특정 간선을 무조건 지나는 최단 경로에 대한 다익스트라이다.
// 이게 좀 다른 점은, 최종 목적지가 정해져있고 최단 거리로 도착할 수 있는 최종 목적지를 오름차순으로 출력해야한다는 것이다.

// 시나리오는 두 개다.

// start -> g -> h -> end
// start -> h -> g -> end
// 다익스트라 세 번(start, g, h)만 하면 된다.

// 하지만 g -> h로 가는 경로는 입력받을 때 따로 해야한다.(다익스트라에서 나오는걸 쓰면 안된다.)
// 왜 그렇냐면, 무조건 g -> h의 간선을 이용해야하는데, 다익스트라에서 나온 경로는 해당 간선이 아닌 다른 간선으로 최단 경로가 나올 수 있기 때문이다.

// 디버깅 포인트
// 이거 개 쓰레기 문제이다.. g -> h를 거쳐서 가는 경로가 전체에서 최단 경로인지까지 생각해봐야한다니..
// 사기당한 기분이 든다..

#include <queue>
#include <iostream>
#include <vector>
#include <functional>
#include <algorithm>

int INF = 200000000;

std::vector<int> dijkstra(const std::vector<std::vector<std::pair<int, int>>>& graph, int start) {
    std::priority_queue<std::pair<int, int>, 
    std::vector<std::pair<int, int>>, 
    std::greater<std::pair<int, int>>> pq;

    std::vector<int> dist(graph.size(), INF);

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        auto cur_info = pq.top();
        int cur_weight = cur_info.first;
        int cur_node = cur_info.second;
        pq.pop();

        if (dist[cur_node] < cur_weight) {
            continue;
        }

        for (auto [next_weight, next_node] : graph[cur_node]) {
            int w = cur_weight + next_weight;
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

    int T;
    std::cin >> T;

    for (int i = 0; i < T; i++) {
        int n, m, t;
        std::cin >> n >> m >> t;

        std::vector<std::vector<std::pair<int, int>>> graph(n + 1);
        std::vector<int> dest(t);

        int s, g, h;
        std::cin >> s >> g >> h;

        int g_to_h;

        for (int i = 0; i < m; i++) {
            int a, b, d;
            std::cin >> a >> b >> d;
            graph[a].push_back({d, b});
            graph[b].push_back({d, a});

            if ((a == g && b == h) || (a == h && b == g)) {
                g_to_h = d;
            }
        }

        for (int i = 0; i < t; i++) {
            int x;
            std::cin >> x;
            dest[i] = x;
        }

        auto dist_from_start = dijkstra(graph, s);
        auto dist_from_g = dijkstra(graph, g);
        auto dist_from_h = dijkstra(graph, h);

        std::vector<int> ans;

        for (int ddest : dest) {
            int dist_1 = dist_from_start[g] + g_to_h + dist_from_h[ddest];
            int dist_2 = dist_from_start[h] + g_to_h + dist_from_g[ddest];
            int dist = std::min(dist_1, dist_2);

            if (dist_from_start[ddest] < INF && dist_from_start[ddest] == dist) {
                ans.push_back(ddest);
            }
        }

        std::sort(ans.begin(), ans.end());

        for (int res : ans) {
            std::cout << res << ' ';
        }
        std::cout << '\n';
    }

    return 0;
}