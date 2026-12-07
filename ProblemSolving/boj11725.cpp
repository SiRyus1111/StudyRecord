// 백준 11725 - 트리의 부모 찾기

// 1번 노드를 시작으로 BFS / DFS 돌리면 된다.(나는 BFS 선택함)
// 이게 입력을 보니까, 간선이 자식 -> 부모 / 부모 -> 자식 둘 다 주어지기 때문에,
// 양방향 간선 그래프로 해놓고,
// visited로 방문 처리(해당 노드의 이전 노드 기록)를 하고,
// 큐에는 std::pair<>로 {이전 노드, 현재 노드} 처럼 기록하면 된다.
// 이전 노드 정보가 필요한 이유는 1번 노드(루트)부터 그래프 탐색하듯이 내려오면 현재 노드의 이전에 탐색한 노드 : 부모 노드이기 때문이다.

// 구현 중 변경사항 : 굳이 이전 노드를 저장할 필요 없겠다..
// BFS 로직이 현재 노드를 다룰 때 다음 노드에 대한 방문 처리를 하기 때문이다.
// 그 때 현재 노드를 visited[다음 노드]에 넣으면 된다.
// visited[next_node] = cur_node;

#include <vector>
#include <iostream>
#include <queue>

std::vector<int> BFS(std::vector<std::vector<int>> graph) {
    std::queue<int> q;
    std::vector<int> visited(graph.size(), -1);

    q.push(1);
    visited[1] = 0;

    while(!q.empty()) {
        int cur_node = q.front();
        q.pop();

        for (int next_node : graph[cur_node]) {
            if (visited[next_node] == -1) {
                visited[next_node] = cur_node;
                q.push(next_node);
            }
        }
    }

    return visited;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;

    std::vector<std::vector<int>> graph(N + 1);
    for (int i = 1; i <= N-1; i++) {
        int a, b;
        std::cin >> a >> b;
        graph[a].push_back(b);
        graph[b].push_back(a);
    }

    std::vector<int> visited = BFS(graph);

    for (int i = 2; i <= N; i++) {
        std::cout << visited[i] << '\n';
    }

    return 0;
}