// 백준 2805 - 나무 자르기

// 이것도 파라매트릭 서치 문제이다.
// 일단 한번 나무를 잘라보고 잘라낸 나무 길이가 원하는 길이보다 어떤지에 따라 조정하면 된다.
// 만약 나무 길이가 원하는 나무 길이보다 작다면, 자르는 높이를 아래로 줄이면 되고,
// 만약 나무 길이가 원하는 나무 길이보다 크다면, 자르는 높이를 위로 올리면 된다.

#include <vector>
#include <iostream>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long N, M;

    std::cin >> N >> M;

    std::vector<long long> trees(N);

    long long res = 0;

    long long max = 0;
    for (int i = 0; i < N; i++) {
        std::cin >> trees[i];
        max = std::max(trees[i], max);
    }

    long long start = 0;
    long long end = max;

    while (start <= end) {
        long long mid = (start + end) / 2;

        long long length_sum = 0;
        for (long long tree : trees) {
            long long length = tree - mid;
            if (length <= 0) {
                continue;
            }
            length_sum += length;
        }

        if (length_sum < M) {
            end = mid - 1;
        }
        else {
            start = mid + 1;
            res = mid;
        }
    }

    std::cout << res << '\n';

    return 0;
}