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

// 2버전 추가 발상 : 스택을 사용(빈 공간을 스택으로 관리, 할당시 Pop() / 해제시 Push())
// 스택의 각 원소는 size가 스택의 원소 개수만큼일 때 마지막으로 빈 공간이 된 메모리 위치.
// MinStack에서 떠올린 발상.
// 더 정확히 설명하자면, 빈 인덱스를 스택 / 큐에 저장해서 관리하는거지. 
// 그리고 빈 인덱스에 할당할 때는 Pop()으로 해당 원소를 제거해주고(어차피 전부 빈 공간을 나타내니 어떤 원소를 Pop()해도 상관 없음)
// 메모리 해제를 해서 빈 인덱스로 반환할 때는 Push()로 해당 원소를 스택 / 큐에 넣어줘서 해당 인덱스가 비어있다는걸 나타내주는거지..

// 2버전 추가 발상 : 해제 인덱스를 (memory - pool) / index_size로 계산(물론 검사도 하고..)
// 검사는 해당 인덱스가 유효한 인덱스인지 / 해당 주소가 유효한 주소인지 검사해야한다.

// 이렇게 하면 할당 / 해제를 O(1)로 할 수 있다.

#include <vector>
#include <stack>

class FixedSizeMemoryPool {
private:

    struct Node{
        char* pointer; // 원래 상수 쓰려고 했는데..
        bool is_full;

        Node() : pointer(nullptr), is_full(false) {

        }
    };

    std::vector<Node> pool_manager;
    std::stack<int> empty_indexes;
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
            empty_indexes.push(i);
        }
    }

    size_t Size() const {
        return size;
    }

    size_t EmptySize() const {
        return capacity - size;
    }

    bool Empty() const {
        return size == 0;
    }

    bool Full() const {
        return size == capacity;
    }

    size_t Alloc(char*& memory) {
        memory = nullptr;
        if (Full()) {
            return 0;
        }

        int empty_index = empty_indexes.top();
        empty_indexes.pop();

        memory = pool_manager[empty_index].pointer;
        pool_manager[empty_index].is_full = true;
        size++;

        return index_size;
    }

    bool Free(char* memory) {
        if (Empty()) {
            return false;
        }

        if (memory - pool < 0 || memory - pool >= capacity * index_size || (memory - pool) % index_size != 0) {
            return false;
        }

        int index = (memory - pool) / index_size;

        if (pool_manager[index].is_full == false) {
            return false;
        }

        empty_indexes.push(index);
        pool_manager[index].is_full = false;
        size--;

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
    assert(pool.Size() == 1);
    assert(pool.Alloc(memory1) == 64);
    assert(pool.Size() == 2);
    assert(pool.Alloc(memory1) == 0);
    assert(pool.Size() == 2);

    std::cout << "AllocTest Success.\n";
}

void AllocFreeTest() {
    FixedSizeMemoryPool pool(64, 2);
    char* memory1;
    char* memory2;
    assert(pool.Alloc(memory1) == 64);
    assert(pool.Alloc(memory2) == 64);
    assert(pool.Size() == 2);
    assert(pool.Free(memory1) == true);
    assert(pool.Size() == 1);
    assert(pool.Free(memory1) == false);
    assert(pool.Size() == 1);
    assert(pool.Free(memory2) == true);
    assert(pool.Size() == 0);
    assert(pool.Free(memory2) == false);
    assert(pool.Size() == 0);
    assert(pool.Alloc(memory2) == 64);
    assert(pool.Alloc(memory1) == 64);
    assert(pool.Size() == 2);

    std::cout << "AllocFreeTest Success.\n";
}

int main() {
    AllocTest();
    AllocFreeTest();

    std::cout << "\nAll Tests Success.\n";
    return 0;
}