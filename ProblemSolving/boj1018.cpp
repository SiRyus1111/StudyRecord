// 백준 1018 - 체스판 다시 칠하기

// 나에게는 낮선 구현 문제이다.
// 이거 어떻게 풀지?

// 일단 2초 / 보드판이 최대 50*50이므로 보드판의 모든 원소를 탐색한다고 하면 한번 탐색당 N^2이다.
// N^3정도까지도 허용될 것 같음.

// 이거 일일히 대조해보는 수 밖에 없는 것 같은데?
// 완성된 보드판 두 개 만들어놓고, 두 2차원 배열이 몇 개가 같은지 일일히 인덱스 돌면서 검사..
// 그러면 64N^2 = O(N^2) 나오겠네..

#include <iostream>
#include <vector>
#include <cstring>
#include <algorithm>

std::vector<std::vector<char>> complete_board_1 = {
    {'B', 'W', 'B', 'W', 'B', 'W', 'B', 'W'},
    {'W', 'B', 'W', 'B', 'W', 'B', 'W', 'B'}, 
    {'B', 'W', 'B', 'W', 'B', 'W', 'B', 'W'},
    {'W', 'B', 'W', 'B', 'W', 'B', 'W', 'B'}, 
    {'B', 'W', 'B', 'W', 'B', 'W', 'B', 'W'},
    {'W', 'B', 'W', 'B', 'W', 'B', 'W', 'B'}, 
    {'B', 'W', 'B', 'W', 'B', 'W', 'B', 'W'},
    {'W', 'B', 'W', 'B', 'W', 'B', 'W', 'B'}
};

std::vector<std::vector<char>> complete_board_2 = {
    {'W', 'B', 'W', 'B', 'W', 'B', 'W', 'B'}, 
    {'B', 'W', 'B', 'W', 'B', 'W', 'B', 'W'},
    {'W', 'B', 'W', 'B', 'W', 'B', 'W', 'B'}, 
    {'B', 'W', 'B', 'W', 'B', 'W', 'B', 'W'},
    {'W', 'B', 'W', 'B', 'W', 'B', 'W', 'B'}, 
    {'B', 'W', 'B', 'W', 'B', 'W', 'B', 'W'},
    {'W', 'B', 'W', 'B', 'W', 'B', 'W', 'B'}, 
    {'B', 'W', 'B', 'W', 'B', 'W', 'B', 'W'}
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, M;

    std::cin >> N >> M;

    std::vector<std::vector<char>> board(N, std::vector<char>(M));

    for (int i = 0; i < N; i++) {
        std::string row;
        std::cin >> row;
        memcpy(board[i].data(), row.data(), row.size());
    }

    int min = 100;

    for (int i = 0; i < N - 7; i++) {
        for (int j = 0; j < M - 7; j++) {
            int count_1 = 0;
            int count_2 = 0;
            for (int k = 0; k < 8; k++) {
                for (int l = 0; l < 8; l++) {
                    if (board[i+k][j+l] != complete_board_1[k][l]) {
                        count_1++;
                    }
                    if (board[i+k][j+l] != complete_board_2[k][l]) {
                        count_2++;
                    }
                }
            }
            min = std::min(count_1, min);
            min = std::min(count_2, min);
        }
    }

    std::cout << min << '\n';

    return 0;
}