// 백준 1244 - 스위치 켜고 끄기

// 그냥 시뮬레이션 문제이다.
// 일단 남학생이든 여학생이든 바운더리(1 <= x <= N) 초과 검사는 해야겠고,
// 각 학생의 규칙에 맞게 구현하면 되는 문제이다.
// 구현이 어려워보이는데, 이건 그냥 하면서 생각하면 되겠다.

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;
    std::vector<int> switches(N+1);

    for (int i = 1; i <= N; i++) {
        std::cin >> switches[i];
    }

    int M;
    std::cin >> M;
    std::vector<std::pair<int, int>> students(M);
    int mask = 1;

    for (int i = 0; i < M; i++) {
        std::cin >> students[i].first >> students[i].second;
    }

    for (auto [sex, num] : students) {
        if (sex == 1) {
            for (int i = 1; i <= N; i++) {
                if (i % num == 0) {
                    switches[i] ^= mask;
                }
            }
            
        }
        else if (sex == 2) {
            for (int i = num, j = num; i <= N && j >= 1; i++, j--) {
                if (switches[i] != switches[j]) {
                    break;
                }
                if (i != j) {
                    switches[i] ^= mask;
                }
                switches[j] ^= mask;
            }
        }
    }

    for (int i = 1; i <= N; i++) {
        std::cout << switches[i] << ' ';
        if (i % 20 == 0) {
            std::cout << '\n';
        }
    }
    std::cout << '\n';

    return 0;
}