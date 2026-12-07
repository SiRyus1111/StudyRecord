#include <vector>

// 테스트 결과 : 검사 316643개 중 실패 0개(성공!)

// 디버깅 포인트 : 함수 이름 잘못 씀(Siftup())(U를 대문자로 써야함) - 컴파일 에러
// 디버깅 포인트 : Top() 함수에서 상수 레퍼런스를 일반 레퍼런스로 캐스팅하려 했음. - 컴파일 에러

template <typename T>
class MaxHeap {
private:
    std::vector<T> heap;
    int heap_size;
    void SiftUp(int node) {
        if (node == 1 || heap[node/2] > heap[node]) {
            return;
        }

        T temp = heap[node/2];
        heap[node/2] = heap[node];
        heap[node] = temp;

        SiftUp(node/2);

        return;
    }

    void SiftDown(int node) {
        if (node * 2 > heap_size) { // 자식 노드가 둘 다 없는 경우 반환
            return;
        }

        // 자식 노드가 하나라도 있는 경우 비교
        int largest = node;

        if (heap[node*2] > heap[largest]) { // 이건 이미 검사함
            largest = node * 2;
        }
        if (node*2+1 <= heap_size && heap[node*2+1] > heap[largest]) {
            largest = node * 2 + 1;
        }

        if (largest == node) {
            return;
        }

        T temp = heap[largest];
        heap[largest] = heap[node];
        heap[node] = temp;

        SiftDown(largest);

        return;
    }
public:
    MaxHeap() : heap_size(0) {
        T initial_value{};
        heap.push_back(initial_value);
    }

    bool Empty() const {
        return heap_size == 0;
    }

    T& Top() {
        return heap[1];
    }

    bool Push(const T& value) {
        heap.push_back(value);
        heap_size++;
        SiftUp(heap_size);
        
        return true;
    }

    bool Pop() {
        if (Empty()) {
            return false;
        }

        T temp = heap[heap_size];
        heap[heap_size] = heap[1];
        heap[1] = temp;

        heap.pop_back();
        heap_size--;

        SiftDown(1);

        return true;
    }
};

#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <random>
#include <string>
#include <vector>

static int g_checks = 0;
static int g_fails = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        ++g_checks;                                                          \
        if (!(cond)) {                                                       \
            ++g_fails;                                                       \
            std::cout << "  [FAIL] line " << __LINE__ << ": " #cond << "\n"; \
        }                                                                    \
    } while (0)

#define RUN(fn)                                  \
    do {                                         \
        std::cout << "[RUN ] " #fn << std::endl; \
        fn();                                    \
    } while (0)

// 힙에서 전부 꺼내서 내림차순인지 확인하고, 꺼낸 개수를 반환
static int DrainAndCheckDescending(MaxHeap<int>& h) {
    int count = 0;
    bool first = true;
    int prev = 0;
    while (!h.Empty()) {
        int cur = h.Top();
        if (!first) {
            CHECK(prev >= cur);
        }
        prev = cur;
        first = false;
        CHECK(h.Pop());
        ++count;
    }
    return count;
}

void TestEmpty() {
    MaxHeap<int> h;
    CHECK(h.Empty());
    CHECK(!h.Pop());
    CHECK(h.Empty());
    CHECK(!h.Pop());
}

void TestSingle() {
    MaxHeap<int> h;
    CHECK(h.Push(5));
    CHECK(!h.Empty());
    CHECK(h.Top() == 5);
    CHECK(h.Pop());
    CHECK(h.Empty());
    CHECK(!h.Pop());
}

void TestTwoAndThree() {
    {
        MaxHeap<int> h;
        h.Push(1);
        h.Push(2);
        CHECK(h.Top() == 2);
        h.Pop();
        CHECK(h.Top() == 1);
        h.Pop();
        CHECK(h.Empty());
    }
    {
        MaxHeap<int> h;
        h.Push(2);
        h.Push(1);
        CHECK(h.Top() == 2);
        h.Pop();
        CHECK(h.Top() == 1);
    }
    {
        MaxHeap<int> h;
        h.Push(2);
        h.Push(3);
        h.Push(1);
        CHECK(h.Top() == 3);
        h.Pop();
        CHECK(h.Top() == 2);
        h.Pop();
        CHECK(h.Top() == 1);
        h.Pop();
        CHECK(h.Empty());
    }
}

void TestAscendingInsert() {
    MaxHeap<int> h;
    for (int i = 1; i <= 10; ++i) {
        h.Push(i);
        CHECK(h.Top() == i);
    }
    for (int i = 10; i >= 1; --i) {
        CHECK(!h.Empty());
        CHECK(h.Top() == i);
        CHECK(h.Pop());
    }
    CHECK(h.Empty());
}

void TestDescendingInsert() {
    MaxHeap<int> h;
    for (int i = 10; i >= 1; --i) {
        h.Push(i);
        CHECK(h.Top() == 10);
    }
    for (int i = 10; i >= 1; --i) {
        CHECK(h.Top() == i);
        CHECK(h.Pop());
    }
    CHECK(h.Empty());
}

void TestDuplicates() {
    MaxHeap<int> h;
    int in[] = {3, 3, 3, 1, 3, 2, 2, 1};
    for (int v : in) h.Push(v);
    int expect[] = {3, 3, 3, 3, 2, 2, 1, 1};
    for (int v : expect) {
        CHECK(!h.Empty());
        CHECK(h.Top() == v);
        CHECK(h.Pop());
    }
    CHECK(h.Empty());
}

void TestAllSame() {
    MaxHeap<int> h;
    for (int i = 0; i < 50; ++i) h.Push(7);
    int n = 0;
    while (!h.Empty()) {
        CHECK(h.Top() == 7);
        h.Pop();
        ++n;
    }
    CHECK(n == 50);
}

void TestNegativeAndZero() {
    MaxHeap<int> h;
    int in[] = {-5, 0, -1, 10, -100, 0, 3};
    for (int v : in) h.Push(v);
    int expect[] = {10, 3, 0, 0, -1, -5, -100};
    for (int v : expect) {
        CHECK(h.Top() == v);
        h.Pop();
    }
    CHECK(h.Empty());
}

void TestInterleaved() {
    MaxHeap<int> h;
    h.Push(5);
    h.Push(1);
    CHECK(h.Top() == 5);
    h.Push(9);
    CHECK(h.Top() == 9);
    h.Pop();
    CHECK(h.Top() == 5);
    h.Push(7);
    CHECK(h.Top() == 7);
    h.Pop();
    CHECK(h.Top() == 5);
    h.Pop();
    CHECK(h.Top() == 1);
    h.Pop();
    CHECK(h.Empty());
    CHECK(!h.Pop());
}

// 전부 비운 뒤 다시 사용해도 정상 동작하는지
void TestReuseAfterEmpty() {
    MaxHeap<int> h;
    for (int round = 0; round < 5; ++round) {
        for (int i = 1; i <= 20; ++i) h.Push(i * (round + 1));
        CHECK(h.Top() == 20 * (round + 1));
        int n = DrainAndCheckDescending(h);
        CHECK(n == 20);
        CHECK(h.Empty());
        CHECK(!h.Pop());
    }
}

// 정렬된 결과 검증 (힙 정렬)
void TestHeapSort() {
    std::mt19937 rng(12345);
    std::uniform_int_distribution<int> dist(-1000, 1000);
    std::vector<int> v;
    MaxHeap<int> h;
    for (int i = 0; i < 5000; ++i) {
        int x = dist(rng);
        v.push_back(x);
        h.Push(x);
    }
    std::sort(v.begin(), v.end(), std::greater<int>());
    for (size_t i = 0; i < v.size(); ++i) {
        CHECK(!h.Empty());
        if (h.Empty()) break;
        CHECK(h.Top() == v[i]);
        h.Pop();
    }
    CHECK(h.Empty());
}

// std::priority_queue 를 정답으로 놓고 무작위 연산 비교
void TestRandomVsPriorityQueue() {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        std::mt19937 rng(seed);
        std::uniform_int_distribution<int> val(-50, 50);
        std::uniform_int_distribution<int> op(0, 99);

        MaxHeap<int> h;
        std::priority_queue<int> ref;

        for (int step = 0; step < 2000; ++step) {
            if (op(rng) < 55) {
                int x = val(rng);
                h.Push(x);
                ref.push(x);
            } else {
                bool expected = !ref.empty();
                bool got = h.Pop();
                CHECK(got == expected);
                if (expected) ref.pop();
            }
            CHECK(h.Empty() == ref.empty());
            if (!ref.empty()) {
                CHECK(h.Top() == ref.top());
            }
            if (g_fails > 20) {
                std::cout << "  (실패가 많아 이 테스트를 중단합니다. seed=" << seed
                          << ", step=" << step << ")\n";
                return;
            }
        }
        while (!ref.empty()) {
            CHECK(!h.Empty());
            if (h.Empty()) break;
            CHECK(h.Top() == ref.top());
            h.Pop();
            ref.pop();
        }
        CHECK(h.Empty());
    }
}

void TestLarge() {
    MaxHeap<int> h;
    const int N = 100000;
    for (int i = 0; i < N; ++i) h.Push((i * 7919) % 100003);
    int n = DrainAndCheckDescending(h);
    CHECK(n == N);
}

void TestString() {
    MaxHeap<std::string> h;
    h.Push("banana");
    h.Push("apple");
    h.Push("cherry");
    h.Push("date");
    CHECK(h.Top() == "date");
    h.Pop();
    CHECK(h.Top() == "cherry");
    h.Pop();
    CHECK(h.Top() == "banana");
    h.Pop();
    CHECK(h.Top() == "apple");
    h.Pop();
    CHECK(h.Empty());
}

struct Item {
    int pri = 0;
    int id = 0;
    bool operator>(const Item& o) const { return pri > o.pri; }
};

void TestCustomType() {
    MaxHeap<Item> h;
    h.Push(Item{3, 1});
    h.Push(Item{9, 2});
    h.Push(Item{1, 3});
    h.Push(Item{5, 4});
    CHECK(h.Top().pri == 9);
    h.Pop();
    CHECK(h.Top().pri == 5);
    h.Pop();
    CHECK(h.Top().pri == 3);
    h.Pop();
    CHECK(h.Top().pri == 1);
    h.Pop();
    CHECK(h.Empty());
}

int main() {
    RUN(TestEmpty);
    RUN(TestSingle);
    RUN(TestTwoAndThree);
    RUN(TestAscendingInsert);
    RUN(TestDescendingInsert);
    RUN(TestDuplicates);
    RUN(TestAllSame);
    RUN(TestNegativeAndZero);
    RUN(TestInterleaved);
    RUN(TestReuseAfterEmpty);
    RUN(TestHeapSort);
    RUN(TestRandomVsPriorityQueue);
    RUN(TestLarge);
    RUN(TestString);
    RUN(TestCustomType);

    std::cout << "\n검사 " << g_checks << "개 중 실패 " << g_fails << "개\n";
    return g_fails == 0 ? 0 : 1;
}