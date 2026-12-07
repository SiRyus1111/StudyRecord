#include <vector>

// 디버깅 포인트 : size를 len씩이 아닌 1씩 증감해서 실제 증감된 크기와 size가 맞지 않는 상황이 발생함.
// size++식을 size += len식으로 바꿔서 해결.
// 기존의 환형 큐에서 하나의 원소씩만 저장했던 것에서 착각을 한 모양.

// 테스트 결과(디버깅 후) : 검사 10777822개 중 실패 0개

class RingBuffer {
private:
    std::vector<char> buffer;
    int size;
    int capacity;
    int front; // 다음에 Pop()될 위치
    int back; // 다음에 Push()될 위치
public:
    RingBuffer(int initial_capacity) 
    : size(0), capacity(initial_capacity), front(0), back(0) {
        buffer.resize(initial_capacity);
    }

    bool Empty() const {
        return size == 0;
    }

    int Size() const {
        return size;
    }

    int EmptySize() const {
        return capacity - size;
    }

    bool Peek(char* data, size_t len) {
        if (Size() < len) {
            return false;
        }

        for (int i = 0; i < len; i++) {
            *(data + i) = buffer[(front + i) % capacity];
        }

        return true;
    }

    bool Push(const char* data, size_t len) {
        if (EmptySize() < len) {
            return false;
        }

        for (int i = 0; i < len; i++) {
            buffer[(back + i) % capacity] = *(data + i);
        }

        back = (back + len) % capacity;
        size += len;

        return true;
    }

    bool Pop(char* data, size_t len) {
        if (Size() < len) {
            return false;
        }

        for (int i = 0; i < len; i++) {
            *(data + i) = buffer[(front + i) % capacity];
        }

        front = (front + len) % capacity;
        size -= len;

        return true;
    }
};

#include <cstring>
#include <deque>
#include <iostream>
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

// 문자열 s 를 Push
static bool PushStr(RingBuffer& rb, const std::string& s) {
    return rb.Push(s.data(), s.size());
}

// len 바이트를 Pop 해서 문자열로 반환 (실패하면 "<FAIL>")
static std::string PopStr(RingBuffer& rb, size_t len) {
    std::string out(len, '\0');
    if (!rb.Pop(len == 0 ? nullptr : &out[0], len)) return "<FAIL>";
    return out;
}

void TestInitialState() {
    RingBuffer rb(8);
    CHECK(rb.Empty());
    CHECK(rb.Size() == 0);
    CHECK(rb.EmptySize() == 8);
}

void TestSingleByte() {
    RingBuffer rb(8);
    char c = 'A';
    CHECK(rb.Push(&c, 1));
    CHECK(!rb.Empty());
    CHECK(rb.Size() == 1);
    CHECK(rb.EmptySize() == 7);

    char out = 0;
    CHECK(rb.Pop(&out, 1));
    CHECK(out == 'A');
    CHECK(rb.Empty());
    CHECK(rb.Size() == 0);
    CHECK(rb.EmptySize() == 8);
}

void TestMultiBytePushPop() {
    RingBuffer rb(16);
    CHECK(PushStr(rb, "hello"));
    CHECK(rb.Size() == 5);
    CHECK(rb.EmptySize() == 11);
    CHECK(PopStr(rb, 5) == "hello");
    CHECK(rb.Size() == 0);
    CHECK(rb.Empty());
}

void TestSizeAccounting() {
    RingBuffer rb(10);
    CHECK(PushStr(rb, "abc"));
    CHECK(rb.Size() == 3);
    CHECK(rb.EmptySize() == 7);
    CHECK(PushStr(rb, "de"));
    CHECK(rb.Size() == 5);
    CHECK(rb.EmptySize() == 5);
    CHECK(PopStr(rb, 4) == "abcd");
    CHECK(rb.Size() == 1);
    CHECK(rb.EmptySize() == 9);
    CHECK(!rb.Empty());
    CHECK(PopStr(rb, 1) == "e");
    CHECK(rb.Empty());
}

void TestOrderIsFifo() {
    RingBuffer rb(16);
    CHECK(PushStr(rb, "ab"));
    CHECK(PushStr(rb, "cd"));
    CHECK(PushStr(rb, "ef"));
    CHECK(PopStr(rb, 1) == "a");
    CHECK(PopStr(rb, 3) == "bcd");
    CHECK(PopStr(rb, 2) == "ef");
    CHECK(rb.Empty());
}

void TestExactlyFull() {
    RingBuffer rb(8);
    CHECK(PushStr(rb, "12345678"));
    CHECK(rb.Size() == 8);
    CHECK(rb.EmptySize() == 0);
    CHECK(!rb.Empty());

    char c = 'x';
    CHECK(!rb.Push(&c, 1));  // 가득 찼으면 실패
    CHECK(rb.Size() == 8);   // 실패해도 상태는 그대로

    CHECK(PopStr(rb, 8) == "12345678");
    CHECK(rb.Empty());
}

void TestOverfillRejectedWithoutSideEffects() {
    RingBuffer rb(8);
    CHECK(PushStr(rb, "abcde"));
    CHECK(!PushStr(rb, "WXYZ"));  // 4바이트는 3칸에 못 들어감
    CHECK(rb.Size() == 5);
    CHECK(rb.EmptySize() == 3);
    CHECK(PopStr(rb, 5) == "abcde");  // 기존 데이터가 망가지지 않아야 함
    CHECK(rb.Empty());
}

void TestPopTooManyRejectedWithoutSideEffects() {
    RingBuffer rb(8);
    char out[16];
    CHECK(!rb.Pop(out, 1));  // 빈 상태에서 Pop
    CHECK(PushStr(rb, "abc"));
    CHECK(!rb.Pop(out, 4));  // 가진 것보다 많이 요구
    CHECK(rb.Size() == 3);
    CHECK(PopStr(rb, 3) == "abc");  // 데이터 그대로
    CHECK(rb.Empty());
}

void TestZeroLength() {
    RingBuffer rb(4);
    char c = 'q';
    CHECK(rb.Push(&c, 0));
    CHECK(rb.Size() == 0);
    CHECK(rb.Empty());
    CHECK(PushStr(rb, "ab"));
    CHECK(rb.Push(&c, 0));
    CHECK(rb.Size() == 2);
    char out = 0;
    CHECK(rb.Pop(&out, 0));
    CHECK(rb.Size() == 2);
    CHECK(PopStr(rb, 2) == "ab");
}

void TestWrapAround() {
    RingBuffer rb(8);
    CHECK(PushStr(rb, "ABCDEF"));
    CHECK(PopStr(rb, 6) == "ABCDEF");  // front/back 이 6 에 위치
    CHECK(PushStr(rb, "123456"));      // 끝을 넘어 앞으로 돌아옴
    CHECK(rb.Size() == 6);
    CHECK(rb.EmptySize() == 2);
    CHECK(PopStr(rb, 6) == "123456");
    CHECK(rb.Empty());
}

void TestWrapAroundPartial() {
    RingBuffer rb(5);
    CHECK(PushStr(rb, "abcd"));
    CHECK(PopStr(rb, 3) == "abc");
    CHECK(PushStr(rb, "efgh"));  // d e f g h → 5칸 가득, 경계를 넘음
    CHECK(rb.Size() == 5);
    CHECK(rb.EmptySize() == 0);
    CHECK(PopStr(rb, 2) == "de");
    CHECK(PushStr(rb, "ij"));
    CHECK(PopStr(rb, 5) == "fghij");
    CHECK(rb.Empty());
}

void TestManyRoundsWrap() {
    RingBuffer rb(5);
    char next = 0;
    char expect = 0;
    for (int round = 0; round < 200; ++round) {
        char in[3];
        for (int i = 0; i < 3; ++i) in[i] = next++;
        CHECK(rb.Push(in, 3));
        char out[3];
        CHECK(rb.Pop(out, 3));
        for (int i = 0; i < 3; ++i) CHECK(out[i] == expect++);
        CHECK(rb.Empty());
    }
}

void TestCapacityOne() {
    RingBuffer rb(1);
    char a = 'a', b = 'b', out = 0;
    CHECK(rb.Push(&a, 1));
    CHECK(rb.EmptySize() == 0);
    CHECK(!rb.Push(&b, 1));
    CHECK(rb.Pop(&out, 1));
    CHECK(out == 'a');
    CHECK(rb.Push(&b, 1));
    CHECK(rb.Pop(&out, 1));
    CHECK(out == 'b');
    CHECK(rb.Empty());
}

void TestAllByteValues() {
    RingBuffer rb(256);
    std::string in(256, '\0');
    for (int i = 0; i < 256; ++i) in[i] = static_cast<char>(i);
    CHECK(PushStr(rb, in));
    CHECK(rb.EmptySize() == 0);
    CHECK(PopStr(rb, 256) == in);
}

void TestInterleavedPartial() {
    RingBuffer rb(8);
    CHECK(PushStr(rb, "1234"));
    CHECK(PopStr(rb, 2) == "12");
    CHECK(PushStr(rb, "56789"));  // 남은 건 34 → 34 56789 = 7바이트
    CHECK(rb.Size() == 7);
    CHECK(PopStr(rb, 3) == "345");
    CHECK(PushStr(rb, "abcd"));
    CHECK(rb.Size() == 8);
    CHECK(PopStr(rb, 8) == "6789abcd");
    CHECK(rb.Empty());
}

// std::deque<char> 를 정답으로 놓고 무작위 연산 비교
void TestRandomVsDeque() {
    for (unsigned seed = 1; seed <= 30; ++seed) {
        std::mt19937 rng(seed);
        int capacity = 1 + rng() % 32;
        RingBuffer rb(capacity);
        std::deque<char> ref;

        for (int step = 0; step < 3000; ++step) {
            size_t len = rng() % (capacity + 4);
            if (rng() % 100 < 50) {
                std::vector<char> in(len);
                for (auto& c : in) c = static_cast<char>(rng());
                bool expected = (len <= capacity - ref.size());
                bool got = rb.Push(in.data(), len);
                CHECK(got == expected);
                if (expected) ref.insert(ref.end(), in.begin(), in.end());
            } else {
                std::vector<char> out(len + 1, 0);
                bool expected = (len <= ref.size());
                bool got = rb.Pop(out.data(), len);
                CHECK(got == expected);
                if (expected) {
                    for (size_t i = 0; i < len; ++i) {
                        CHECK(out[i] == ref.front());
                        ref.pop_front();
                    }
                }
            }
            CHECK(rb.Size() == (int)ref.size());
            CHECK(rb.EmptySize() == capacity - (int)ref.size());
            CHECK(rb.Empty() == ref.empty());
            if (g_fails > 20) {
                std::cout << "  (실패가 많아 이 테스트를 중단합니다. seed=" << seed
                          << ", capacity=" << capacity << ", step=" << step << ")\n";
                return;
            }
        }
    }
}

void TestLargeStream() {
    RingBuffer rb(1024);
    std::mt19937 rng(777);
    unsigned long long pushed = 0, popped = 0;
    unsigned char next = 0, expect = 0;
    for (int i = 0; i < 200000; ++i) {
        size_t len = 1 + rng() % 100;
        if (rb.EmptySize() >= (int)len) {
            std::vector<char> in(len);
            for (auto& c : in) c = static_cast<char>(next++);
            CHECK(rb.Push(in.data(), len));
            pushed += len;
        }
        size_t take = 1 + rng() % 100;
        if (rb.Size() >= (int)take) {
            std::vector<char> out(take);
            CHECK(rb.Pop(out.data(), take));
            for (char c : out) {
                CHECK((unsigned char)c == expect);
                ++expect;
            }
            popped += take;
        }
        if (g_fails > 20) return;
    }
    CHECK(rb.Size() == (int)(pushed - popped));
}

int main() {
    RUN(TestInitialState);
    RUN(TestSingleByte);
    RUN(TestMultiBytePushPop);
    RUN(TestSizeAccounting);
    RUN(TestOrderIsFifo);
    RUN(TestExactlyFull);
    RUN(TestOverfillRejectedWithoutSideEffects);
    RUN(TestPopTooManyRejectedWithoutSideEffects);
    RUN(TestZeroLength);
    RUN(TestWrapAround);
    RUN(TestWrapAroundPartial);
    RUN(TestManyRoundsWrap);
    RUN(TestCapacityOne);
    RUN(TestAllByteValues);
    RUN(TestInterleavedPartial);
    RUN(TestRandomVsDeque);
    RUN(TestLargeStream);

    std::cout << "\n검사 " << g_checks << "개 중 실패 " << g_fails << "개\n";
    return g_fails == 0 ? 0 : 1;
}