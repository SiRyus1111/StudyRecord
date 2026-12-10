// CV와 mutex를 이용한 스레드 안전 큐
// std::queue 클래스를 그대로 사용합니다.
// 저것까지 하라고 하는건 좀 오바임.. 분량 너무 많아..
// 자료구조의 모든 것을 다 구현하라고 하는건 솔직히 좀..
// 이미 구현할 수 있는건 빼자.. 이미 링 버퍼(사실상 환형 큐) 해봤음..

// ADT

// 멤버 변수
// 1. std::queue
// 2. std::mutex
// 3. std::condition_variable
// 4. bool closing : 종료를 위한 변수

// 멤버 함수

// 1. TryPop() : 말 그대로 한번만 Pop() 시도하고 빠지는 함수, true / false반환.
// 2. WaitPop() : 말 그대로 새 원소가 Push() 될 때까지 기다리다 Pop() 하는 함수.
// 3. Push() : 말 그대로 Push() 하는 함수
// 4. Close() : 종료를 위한 함수

#include <queue>
#include <mutex>
#include <condition_variable>

template <typename T>
class ThreadSafeQueue {
private:
    std::queue<T> q;
    std::mutex mtx;
    std::condition_variable cv;
    bool closing;
public:
    ThreadSafeQueue() : closing(false) {

    }
    ~ThreadSafeQueue() {

    }

    void Push(const T& value) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            q.push(value);
        }
        cv.notify_one();
    }

    bool TryPop(T& data) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            if (q.empty()) {
                return false;
            }
            else {
                data = q.front();
                q.pop();

                return true;
            }
        }
    }

    bool WaitPop(T& data) {
        {
            std::unique_lock<std::mutex> lock(mtx);
            while (q.empty() && !closing) {
                cv.wait(lock);
            }

            if (closing == true) {
                return false;
            }

            data = q.front();
            q.pop();
        }

        return true;
    }

    void Close() {
        {
            std::lock_guard<std::mutex> lock(mtx);
            closing = true;
        }
        cv.notify_all();
    }
};

#include <cassert>
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <atomic>
#include <string>
#include <future>
#include <cstdlib>

// 1. 빈 큐 테스트
void EmptyTest() {
    ThreadSafeQueue<int> q;
    int data = 0;

    assert(q.TryPop(data) == false);

    std::cout << "EmptyTest Success.\n";
}

// 2. 기본 Push / TryPop 테스트
void PushPopTest() {
    ThreadSafeQueue<int> q;
    int data = 0;

    q.Push(10);
    q.Push(20);
    q.Push(30);

    assert(q.TryPop(data) == true);
    assert(data == 10);

    assert(q.TryPop(data) == true);
    assert(data == 20);

    assert(q.TryPop(data) == true);
    assert(data == 30);

    assert(q.TryPop(data) == false);

    std::cout << "PushPopTest Success.\n";
}

// 3. 원소가 이미 존재할 때의 WaitPop
void WaitPopTest() {
    ThreadSafeQueue<int> q;
    int data = 0;

    q.Push(100);
    q.Push(200);

    assert(q.WaitPop(data) == true);
    assert(data == 100);

    assert(q.WaitPop(data) == true);
    assert(data == 200);

    std::cout << "WaitPopTest Success.\n";
}

// 4. 대기 중인 소비자 깨우기
void BlockingTest() {
    ThreadSafeQueue<int> q;

    auto consumer = std::async(std::launch::async, [&]() {
        int data = 0;

        assert(q.WaitPop(data) == true);
        assert(data == 42);
    });

    std::this_thread::sleep_for(
        std::chrono::milliseconds(100)
    );

    assert(
        consumer.wait_for(std::chrono::milliseconds(0))
        == std::future_status::timeout
    );

    q.Push(42);

    if (consumer.wait_for(std::chrono::seconds(3))
        != std::future_status::ready) {
        std::cerr << "BlockingTest Timeout.\n";
        std::abort();
    }

    consumer.get();

    std::cout << "BlockingTest Success.\n";
}

// 5. 단일 생산자 / 단일 소비자
void SPSCTest() {
    ThreadSafeQueue<int> q;

    constexpr int COUNT = 10000;

    std::thread producer([&]() {
        for (int i = 0; i < COUNT; i++) {
            q.Push(i);
        }
    });

    auto consumer = std::async(std::launch::async, [&]() {
        int data = 0;

        for (int i = 0; i < COUNT; i++) {
            assert(q.WaitPop(data) == true);
            assert(data == i);
        }
    });

    producer.join();

    if (consumer.wait_for(std::chrono::seconds(5))
        != std::future_status::ready) {
        std::cerr << "SPSCTest Timeout.\n";
        std::abort();
    }

    consumer.get();

    int data = 0;
    assert(q.TryPop(data) == false);

    std::cout << "SPSCTest Success.\n";
}

// 6. 다중 생산자 / 다중 소비자
void MPMCTest() {
    ThreadSafeQueue<int> q;

    constexpr int PRODUCERS = 4;
    constexpr int CONSUMERS = 4;
    constexpr int COUNT = 10000;
    constexpr int TOTAL = PRODUCERS * COUNT;

    std::vector<std::atomic<int>> received(TOTAL);

    for (auto& count : received) {
        count.store(0);
    }

    std::vector<std::thread> producers;
    std::vector<std::future<void>> consumers;

    for (int i = 0; i < CONSUMERS; i++) {
        consumers.push_back(
            std::async(std::launch::async, [&]() {
                int data = 0;

                for (int j = 0; j < TOTAL / CONSUMERS; j++) {
                    assert(q.WaitPop(data) == true);

                    assert(data >= 0);
                    assert(data < TOTAL);

                    received[data].fetch_add(1);
                }
            })
        );
    }

    for (int i = 0; i < PRODUCERS; i++) {
        producers.emplace_back([&, i]() {
            for (int j = 0; j < COUNT; j++) {
                q.Push(i * COUNT + j);
            }
        });
    }

    for (auto& producer : producers) {
        producer.join();
    }

    for (auto& consumer : consumers) {
        if (consumer.wait_for(std::chrono::seconds(10))
            != std::future_status::ready) {
            std::cerr << "MPMCTest Timeout.\n";
            std::abort();
        }

        consumer.get();
    }

    // 모든 원소가 정확히 한 번씩 소비되었는지 검사
    for (int i = 0; i < TOTAL; i++) {
        assert(received[i].load() == 1);
    }

    int data = 0;
    assert(q.TryPop(data) == false);

    std::cout << "MPMCTest Success.\n";
}

// 7. Close를 통한 단일 소비자 종료
void CloseTest() {
    ThreadSafeQueue<int> q;

    auto consumer = std::async(std::launch::async, [&]() {
        int data = 0;

        assert(q.WaitPop(data) == false);
    });

    std::this_thread::sleep_for(
        std::chrono::milliseconds(100)
    );

    q.Close();

    if (consumer.wait_for(std::chrono::seconds(3))
        != std::future_status::ready) {
        std::cerr << "CloseTest Timeout.\n";
        std::abort();
    }

    consumer.get();

    std::cout << "CloseTest Success.\n";
}

// 8. Close를 통한 다중 소비자 종료
void MultipleCloseTest() {
    ThreadSafeQueue<int> q;

    constexpr int COUNT = 8;

    std::vector<std::future<void>> consumers;
    std::atomic<int> finished{0};

    for (int i = 0; i < COUNT; i++) {
        consumers.push_back(
            std::async(std::launch::async, [&]() {
                int data = 0;

                assert(q.WaitPop(data) == false);

                finished.fetch_add(1);
            })
        );
    }

    std::this_thread::sleep_for(
        std::chrono::milliseconds(100)
    );

    q.Close();

    for (auto& consumer : consumers) {
        if (consumer.wait_for(std::chrono::seconds(3))
            != std::future_status::ready) {
            std::cerr << "MultipleCloseTest Timeout.\n";
            std::abort();
        }

        consumer.get();
    }

    assert(finished.load() == COUNT);

    std::cout << "MultipleCloseTest Success.\n";
}

// 9. 종료 이후 WaitPop 테스트
void AlreadyClosedTest() {
    ThreadSafeQueue<int> q;

    q.Close();

    int data = 0;
    assert(q.WaitPop(data) == false);

    std::cout << "AlreadyClosedTest Success.\n";
}

// 10. 템플릿 테스트
void TemplateTest() {
    ThreadSafeQueue<std::string> q;
    std::string data;

    q.Push("Hello");
    q.Push("World");

    assert(q.TryPop(data) == true);
    assert(data == "Hello");

    assert(q.WaitPop(data) == true);
    assert(data == "World");

    assert(q.TryPop(data) == false);

    std::cout << "TemplateTest Success.\n";
}

int main() {
    EmptyTest();
    PushPopTest();
    WaitPopTest();
    BlockingTest();
    SPSCTest();
    MPMCTest();
    CloseTest();
    MultipleCloseTest();
    AlreadyClosedTest();
    TemplateTest();

    std::cout << "\nAll Tests Success.\n";

    return 0;
}