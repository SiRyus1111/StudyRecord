// 고정 크기 메모리 풀

// ADT
// 멤버 변수 : 
// 각 인덱스(부분)를 관리할 배열(std::vector<Node>)(Node는 pointer / is_full로 구성되어있다.)
// 왜 std::unordered_map을 쓰지 않고 std::vector를 쓰냐면 node의 각 원소를 기준으로 탐색을 해야하는 경우가 있기 때문이다.
// size / capacity
// 인덱스만 관리하고 그 인덱스 내부는 어떻게 쓰든 상관 없게 하자.

// 멤버 함수

// Alloc() : 메모리를 할당받는 함수. 무조건 한 부분 씩만 할당 가능, 빈 공간을 할당받음.
// 반환값 : 할당받은 메모리 크기를 size_t로 반환받음. 할당받지 못했다면 0 반환.

// 할당받은 메모리의 메모리 경계 침범은 어떻게 하는게 좋을까.. 이건 아이디어가 안 떠오름..
// 그냥 이 객체 사용자가 Alloc()으로 반환받은 값을 기반으로 관리하는걸로 하자.. 지금은.. 이건 내가 못하겠다.

// free() : 메모리를 해제하는 함수. 무조건 한 부분 씩만 해제 가능, 전에 Alloc()으로 할당받았던 메모리를 할당 해제함.
// 매개변수로 주소 그대로 받음.
// 반환값 : true / false

// 디버깅 포인트 : capacity에 _index_size를 대입함(타이핑 실수)
// 디버깅 포인트 : Alloc()할 때 입력받는 포인터 변수에 대해서 레퍼런스 / 포인터를 사용하지 않아서 값이 밖으로 전달되지 않았음.

#include <vector>

class FixedSizeMemoryPool {
private:

    struct Node{
        char* pointer; // 원래 상수 쓰려고 했는데..
        bool is_full;

        Node() : pointer(nullptr), is_full(false) {

        }
    };

    std::vector<Node> pool_manager;
    char* pool;
    size_t size;
    size_t capacity;
    size_t index_size;
public:
    FixedSizeMemoryPool(size_t _index_size, size_t _pool_size) 
    : size(0), capacity(_pool_size), index_size(_index_size) {
        pool = new char[_index_size * _pool_size];
        pool_manager.resize(_pool_size);
        char* pointer = pool;
        for(int i = 0; i < _pool_size; i++) {
            pool_manager[i].pointer = pointer + (_index_size * i);
        }
    }

    size_t Alloc(char*& memory) {
        memory = nullptr;
        for (int i = 0; i < capacity; i++) {
            if (pool_manager[i].is_full == false) {
                memory = pool_manager[i].pointer;
                pool_manager[i].is_full = true;
                size++;
                break;
            }
        }

        if (memory == nullptr) {
            return 0;
        }

        return index_size;
    }

    bool Free(char* memory) {
        int index = -1;
        for (int i = 0; i < capacity; i++) {
            if (pool_manager[i].pointer == memory && pool_manager[i].is_full == true) {
                index = i;
                pool_manager[i].is_full = false;
                size--;
            }
        }

        if (index == -1) {
            return false;
        }

        return true;
    }

    ~FixedSizeMemoryPool() {
        delete[] pool;
    }
};

// 테스트를 짤 때는 이 자료구조가 감당해야할 것만 테스트하는게 중요하다.
// 사용자가 감당해야할 것은 테스트하지 않는다.
#include <cassert>
#include <iostream>

void AllocTest() {
    FixedSizeMemoryPool pool(64, 2);
    char* memory1;
    assert(pool.Alloc(memory1) == 64);
    assert(pool.Alloc(memory1) == 64);
    assert(pool.Alloc(memory1) == 0);

    std::cout << "AllocTest Success.\n";
}

void AllocFreeTest() {
    FixedSizeMemoryPool pool(64, 2);
    char* memory1;
    char* memory2;
    assert(pool.Alloc(memory1) == 64);
    assert(pool.Alloc(memory2) == 64);
    assert(pool.Free(memory1) == true);
    assert(pool.Free(memory1) == false);
    assert(pool.Free(memory2) == true);
    assert(pool.Free(memory2) == false);
    assert(pool.Alloc(memory2) == 64);
    assert(pool.Alloc(memory1) == 64);

    std::cout << "AllocFreeTest Success.\n";
}

int main() {
    AllocTest();
    AllocFreeTest();

    std::cout << "\nAll Tests Success.\n";
    return 0;
}