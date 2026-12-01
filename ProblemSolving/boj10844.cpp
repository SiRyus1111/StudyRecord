// 백준 10844 - 쉬운 계단 수

// 이건 DP 문제이다.
// dp[i]를 i자리 수에서의 계단 수의 개수로 놓고,
// 점화식만 구하면 되는데.. 점화식을 어케 구하지.. 일단 dp[i-1]밖에 필요가 없다.

// 점화식을 구해보자..
// 아 이거 그냥 정수삼각형 / RGB 거리 문제마냥 계단 수에서 마지막으로 끝나는 수 j를 dp[i][j]로 놓으면 어떨까?
// dp[i][j] = dp[i-1][j-1] + dp[i-1][j+1]
// 이게 점화식이 아닐까?

// 그리고 추가로 0번 / 9번은 예외처리 따로 해주고..

// 어렵다..

#include <vector>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;

    std::cin >> N;

    if (N == 1) {
        std::cout << 9 << '\n';
        return 0;
    }

    std::vector<std::vector<long long>> dp(N + 1, std::vector<long long>(10, 0));

    for (int i = 1; i <= 9; i++) {
        dp[1][i] = 1;
    }

    dp[2][0] = dp[1][1];
    dp[2][9] = dp[1][8];
    for (int i = 1; i <= 8; i++) {
        dp[2][i] = dp[1][i-1] + dp[1][i+1];
    }

    for (int i = 3; i <= N; i++) {
        dp[i][0] = dp[i-1][1] % 1000000000;
        dp[i][9] = dp[i-1][8] % 1000000000;
        for (int j = 1; j <= 8; j++) {
            dp[i][j] = (dp[i-1][j-1] + dp[i-1][j+1]) % 1000000000;
        }
    }

    long long sum = 0;
    for (long long val : dp[N]) {
        sum = (sum + val) % 1000000000;
    }

    std::cout << sum << '\n';

    return 0;
}