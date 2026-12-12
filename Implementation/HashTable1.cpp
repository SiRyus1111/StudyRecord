// 해시 테이블
// 해시 함수같은건 잘 모르겠고,
// 그냥 나누기 함수를 쓰도록 하자. 나머지 연산자 쓰는거..
// 그리고 해시 충돌 해결같은 경우 체이닝(리스트 쓰는거)으로 해결하자.
// 이러면 오버플로우 걱정도 없고..

// 일단 해시 함수로 각 인덱스를 찝는 동작하는 연결리스트 여러 개라고 보면 좋을 듯.

// 동작은 Push() / Peek() / Pop() / Empty() / Size() 정도면 되겠지 뭐..

#include <vector>
#include <stdexcept>

constexpr int ROW_NUM = 10;

template <typename V>
class HashTable {
private:
    struct Node {
        unsigned int key;
        V value;
        Node* next;

        Node(const unsigned int& _key, const V& _value) : key(_key), value(_value), next(nullptr) {

        }
    };

    std::vector<Node*> table;
    size_t size;
    
    unsigned int Hash(unsigned int key) {
        return key % ROW_NUM;
    }
public:
    HashTable() : size(0) {
        table.resize(ROW_NUM);
        for (int i = 0; i < ROW_NUM; i++) {
            table[i] = new Node({}, {});
        }
    }

    bool Empty() {
        return size == 0;
    }

    size_t Size() {
        return size;
    }

    void Peek(const unsigned int& key, V& value) {
        if (Empty()) {
            throw std::out_of_range("해시 테이블 비어있음.");
        }

        unsigned int hash_key = Hash(key);

        if (table[hash_key]->next != nullptr) {
            bool is_found = false;
            Node* current = table[hash_key]->next;

            while (current != nullptr) {
                if (key == current->key) {
                    value = current->value;
                    is_found = true;
                    break;
                }
                current = current->next;
            }
            if (is_found == false) {
                throw std::out_of_range("해당 키 존재하지 않음.");
            }
        }
        else {
            throw std::out_of_range("해당 키 존재하지 않음. 해당 버킷에는 슬롯이 0개.");
        }

        return;
    }

    void Push(const unsigned int& key, const V& value) {
        unsigned int hash_key = Hash(key);

        Node* current = table[hash_key];
        while (current->next != nullptr) {
            current = current->next;
        }

        Node* new_node = new Node(key, value);
        current->next = new_node;

        size++;

        return;
    }

    void Pop(const unsigned int& key) {
        if (Empty()) {
            throw std::out_of_range("해시 테이블 비어있음.");
        }

        unsigned int hash_key = Hash(key);

        if (table[hash_key]->next != nullptr) {
            Node* current = table[hash_key]->next;
            Node* prev = table[hash_key];
            bool is_deleted = false;

            while (current != nullptr) {
                if (current->key == key) {
                    prev->next = current->next;
                    delete current;
                    is_deleted = true;
                    size--;
                    break;
                }

                prev = current;
                current = current->next;
            }

            if (is_deleted == false) {
                throw std::out_of_range("해당 키 존재하지 않음. 삭제 못함.");
            }
        }
        else {
            throw std::out_of_range("해당 키 존재하지 않음. 해당 버킷에는 슬롯이 0개.");
        }

        return;
    }

};

#include <iostream>
#include <string>
#include <stdexcept>

void Check(bool condition) {
    if (!condition) {
        throw std::runtime_error("검증 실패");
    }
}

template <typename F>
void ExpectException(F func) {
    try {
        func();
    }
    catch (const std::out_of_range&) {
        return;
    }

    throw std::runtime_error("예외가 발생하지 않음");
}

void RunTest(const char* name, void (*test)()) {
    try {
        test();
        std::cout << "[PASS] " << name << '\n';
    }
    catch (const std::exception& e) {
        std::cout << "[FAIL] " << name
                  << " : " << e.what() << '\n';
    }
    catch (...) {
        std::cout << "[FAIL] " << name
                  << " : Unknown exception\n";
    }
}

// 1. 초기 상태
void EmptyTest() {
    HashTable<int> table;

    Check(table.Empty());
    Check(table.Size() == 0);
}

// 2. 단일 원소 삽입
void PushTest() {
    HashTable<int> table;

    table.Push(1, 100);

    Check(!table.Empty());
    Check(table.Size() == 1);
}

// 3. 여러 원소 삽입 및 탐색
void PeekTest() {
    HashTable<int> table;

    table.Push(1, 100);
    table.Push(2, 200);
    table.Push(3, 300);

    int value = 0;

    table.Peek(1, value);
    Check(value == 100);

    table.Peek(2, value);
    Check(value == 200);

    table.Peek(3, value);
    Check(value == 300);

    Check(table.Size() == 3);
}

// 4. 해시 충돌
void CollisionTest() {
    HashTable<int> table;

    table.Push(1, 100);
    table.Push(11, 200);
    table.Push(21, 300);
    table.Push(31, 400);

    int value = 0;

    table.Peek(1, value);
    Check(value == 100);

    table.Peek(11, value);
    Check(value == 200);

    table.Peek(21, value);
    Check(value == 300);

    table.Peek(31, value);
    Check(value == 400);

    Check(table.Size() == 4);
}

// 5. 단일 원소 삭제
void PopTest() {
    HashTable<int> table;

    table.Push(1, 100);
    table.Pop(1);

    Check(table.Size() == 0);
    Check(table.Empty());

    int value = 0;

    ExpectException([&]() {
        table.Peek(1, value);
    });
}

// 6. 체인의 첫 번째 노드 삭제
void PopFirstTest() {
    HashTable<int> table;

    table.Push(1, 100);
    table.Push(11, 200);
    table.Push(21, 300);

    table.Pop(1);

    Check(table.Size() == 2);

    int value = 0;

    table.Peek(11, value);
    Check(value == 200);

    table.Peek(21, value);
    Check(value == 300);

    ExpectException([&]() {
        table.Peek(1, value);
    });
}

// 7. 체인의 중간 노드 삭제
void PopMiddleTest() {
    HashTable<int> table;

    table.Push(1, 100);
    table.Push(11, 200);
    table.Push(21, 300);

    table.Pop(11);

    Check(table.Size() == 2);

    int value = 0;

    table.Peek(1, value);
    Check(value == 100);

    table.Peek(21, value);
    Check(value == 300);

    ExpectException([&]() {
        table.Peek(11, value);
    });
}

// 8. 체인의 마지막 노드 삭제
void PopLastTest() {
    HashTable<int> table;

    table.Push(1, 100);
    table.Push(11, 200);
    table.Push(21, 300);

    table.Pop(21);

    Check(table.Size() == 2);

    int value = 0;

    table.Peek(1, value);
    Check(value == 100);

    table.Peek(11, value);
    Check(value == 200);

    ExpectException([&]() {
        table.Peek(21, value);
    });
}

// 9. 빈 테이블 탐색
void EmptyPeekTest() {
    HashTable<int> table;
    int value = 0;

    ExpectException([&]() {
        table.Peek(1, value);
    });
}

// 10. 빈 테이블 삭제
void EmptyPopTest() {
    HashTable<int> table;

    ExpectException([&]() {
        table.Pop(1);
    });
}

// 11. 존재하지 않는 키 탐색 (빈 버킷)
void MissingPeekEmptyBucketTest() {
    HashTable<int> table;

    table.Push(1, 100);

    int value = 0;

    ExpectException([&]() {
        table.Peek(2, value);
    });
}

// 12. 존재하지 않는 키 탐색 (충돌 버킷)
void MissingPeekCollisionTest() {
    HashTable<int> table;

    table.Push(1, 100);
    table.Push(11, 200);

    int value = 0;

    ExpectException([&]() {
        table.Peek(21, value);
    });

    Check(table.Size() == 2);
}

// 13. 존재하지 않는 키 삭제 (빈 버킷)
void MissingPopEmptyBucketTest() {
    HashTable<int> table;

    table.Push(1, 100);

    ExpectException([&]() {
        table.Pop(2);
    });

    Check(table.Size() == 1);

    int value = 0;

    table.Peek(1, value);
    Check(value == 100);
}

// 14. 존재하지 않는 키 삭제 (충돌 버킷)
void MissingPopCollisionTest() {
    HashTable<int> table;

    table.Push(1, 100);
    table.Push(11, 200);

    ExpectException([&]() {
        table.Pop(21);
    });

    Check(table.Size() == 2);

    int value = 0;

    table.Peek(1, value);
    Check(value == 100);

    table.Peek(11, value);
    Check(value == 200);
}

// 15. 모든 원소 삭제 후 재삽입
void ReuseTest() {
    HashTable<int> table;

    table.Push(1, 100);
    table.Push(11, 200);

    table.Pop(1);
    table.Pop(11);

    Check(table.Empty());
    Check(table.Size() == 0);

    table.Push(21, 300);

    int value = 0;

    table.Peek(21, value);

    Check(value == 300);
    Check(table.Size() == 1);
    Check(!table.Empty());
}

// 16. 문자열 타입
void StringTest() {
    HashTable<std::string> table;

    table.Push(1, "Hello");
    table.Push(11, "World");

    std::string value;

    table.Peek(1, value);
    Check(value == "Hello");

    table.Peek(11, value);
    Check(value == "World");

    table.Pop(1);

    Check(table.Size() == 1);

    ExpectException([&]() {
        table.Peek(1, value);
    });

    table.Peek(11, value);
    Check(value == "World");
}

// 17. 키가 0인 경우
void ZeroKeyTest() {
    HashTable<int> table;

    table.Push(0, 123);
    table.Push(10, 456);

    int value = 0;

    table.Peek(0, value);
    Check(value == 123);

    table.Peek(10, value);
    Check(value == 456);

    table.Pop(0);

    Check(table.Size() == 1);

    ExpectException([&]() {
        table.Peek(0, value);
    });

    table.Peek(10, value);
    Check(value == 456);
}

// 18. 대량 삽입, 탐색, 삭제
void StressTest() {
    HashTable<int> table;

    constexpr int COUNT = 1000;

    for (int i = 0; i < COUNT; i++) {
        table.Push(i, i * 10);
    }

    Check(table.Size() == COUNT);

    int value = 0;

    for (int i = 0; i < COUNT; i++) {
        table.Peek(i, value);
        Check(value == i * 10);
    }

    for (int i = 0; i < COUNT; i++) {
        table.Pop(i);

        Check(table.Size() == COUNT - i - 1);

        ExpectException([&]() {
            table.Peek(i, value);
        });
    }

    Check(table.Empty());
    Check(table.Size() == 0);
}

int main() {
    RunTest("EmptyTest", EmptyTest);
    RunTest("PushTest", PushTest);
    RunTest("PeekTest", PeekTest);
    RunTest("CollisionTest", CollisionTest);
    RunTest("PopTest", PopTest);
    RunTest("PopFirstTest", PopFirstTest);
    RunTest("PopMiddleTest", PopMiddleTest);
    RunTest("PopLastTest", PopLastTest);
    RunTest("EmptyPeekTest", EmptyPeekTest);
    RunTest("EmptyPopTest", EmptyPopTest);
    RunTest("MissingPeekEmptyBucketTest", MissingPeekEmptyBucketTest);
    RunTest("MissingPeekCollisionTest", MissingPeekCollisionTest);
    RunTest("MissingPopEmptyBucketTest", MissingPopEmptyBucketTest);
    RunTest("MissingPopCollisionTest", MissingPopCollisionTest);
    RunTest("ReuseTest", ReuseTest);
    RunTest("StringTest", StringTest);
    RunTest("ZeroKeyTest", ZeroKeyTest);
    RunTest("StressTest", StressTest);

    std::cout << "\nAll tests finished.\n";

    return 0;
}