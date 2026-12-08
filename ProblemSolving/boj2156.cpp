// 백준 2156 - 포도주 시식

// 조금 난이도가 있는 DP 문제이다.
// 뭔가 상태 전이도가 생각나는 기분이다.

// dp[i][0] : 해당 지점까지 i잔 째까지 마셨고 현재 0잔 연속으로 마셨을 경우(이번 잔은 안마심)의 마신 포도주의 최댓값
// dp[i][1] : 해당 지점까지 i잔 째까지 마셨고 현재 1잔 연속으로 마셨을 경우(저번 잔은 안마시고 이번 잔은 마심)의 마신 포도주의 최댓값
// dp[i][2] : 해당 지점까지 i잔 째까지 마셨고 현재 2잔 연속으로 마셨을 경우(저번 잔과 이번잔을 마심)의 마신 포도주의 최댓값

// 상태 전이는 이렇게 된다.
// dp[i-1][0] + wine[i] -> dp[i][1] : 안 마셔야만 이번에 한 잔을 연속으로 마실 수 있기 떄문에
// dp[i-1][1] + wine[i] -> dp[i][2] : 저번에 마셨어야만 이번에 두 잔을 연속으로 마시기 때문에
// max(dp[i-1][0], dp[i-1][1], dp[i-1][2]) -> dp[i][0] : 몇 칸이든 건너뛸 수 있으므로 dp[i-1][0]도 포함

// 모르겠다 뷁..

#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;

    std::vector<int> wine(N);
    std::vector<std::vector<int>> dp(N, std::vector<int>(3));

    for (int i = 0; i < N; i++) {
        std::cin >> wine[i];
    }

    dp[0][0] = 0;
    dp[0][1] = wine[0];
    dp[0][2] = 0;

    for (int i = 1; i < N; i++) {
        dp[i][0] = std::max(dp[i-1][0], std::max(dp[i-1][1], dp[i-1][2]));
        dp[i][1] = dp[i-1][0] + wine[i];
        dp[i][2] = dp[i-1][1] + wine[i];
    }

    std::cout << std::max(dp[N-1][0], std::max(dp[N-1][1], dp[N-1][2])) << '\n';

    return 0;
}