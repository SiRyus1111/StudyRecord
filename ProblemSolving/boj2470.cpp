// 백준 2470 - 두 용액

// 쉬운 투 포인터 문제이다.
// 그냥 정렬 후 양 끝에서 시작해서 점점 가운데로 당기며 두 값을 더한 값의 최솟값을 기록하면 된다.

// 어느 포인터를 당길지는 두 값을 더한 값이 양수인지 음수인지를 보면 된다.
// 양수라면, 값이 너무 크다는 말이므로 오른쪽 포인터를 당기고,
// 음수라면, 값이 너무 작다는 말이므로 왼쪽 포인터를 당긴다.

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;

    std::vector<int> liquid(N);

    for (int i = 0; i < N; i++) {
        std::cin >> liquid[i];
    }

    std::sort(liquid.begin(), liquid.end());

    int left = 0;
    int right = N - 1;
    int min = 2000000000;
    std::pair<int, int> res;

    while (left != right) {
        int sum = liquid[left] + liquid[right];
        int abs_sum = abs(sum);

        if (min > abs_sum) {
            res.first = liquid[left];
            res.second = liquid[right];
            min = abs_sum;
        }

        if (sum == 0) {
            res.first = liquid[left];
            res.second = liquid[right];
            break;
        } 
        else if (sum < 0) {
            left++;
        }
        else {
            right--;
        }
    }
    
    std::cout << res.first << ' ' << res.second << '\n';

    return 0;
}