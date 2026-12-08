// 이중 링크드 리스트.

// 멤버 변수
// 1. Head 노드 / Tail 노드(단순 포인터가 아닌 노드를 둬서 예외 처리의 복잡성 완화, 하지만 인덱스 계산 방식이 어려워짐)
// 2. Size(자료구조에서 필수급.)

// 멤버 함수
// Push() : 인덱스와 데이터를 받아서 Push() / 인덱스가 범위 밖이라면 false 반환, 제대로 Push()됐다면 true 반환.

// Peek() : 해당 인덱스에 대한 데이터를 반환, 예외 상황인 경우 예외 터트림.

// Pop() : 해당 인덱스에 대한 데이터를 삭제. 예외 상황인 경우 false 반환, 제대로 Pop() 됐다면 true 반환.

// Size() : size를 반환

// Empty() : size == 0을 반환

// 디버깅 포인트 : 쓸데없는 마지막 노드 삽입 분기.
// 계속 디버거를 이용해 메모리 값을 보다가 마지막 노드 삽입 분기가 필요없는걸 발견함.
// 오히려 마지막 노드 삽입 분기를 따르면 문제가 생김. 인덱스가 1 적어짐. 그래서 nullptr 참조로 저승행..
// 나는 마지막 노드의 경우 추가적인 삽입 분기가 필요한 줄 알았지..
// prev가 아니라 current(즉 next)로 봤었음.

// 디버깅 포인트 : Pop()에서 size-- 안함..
// 이런 실수 계속하네.. 그래도 이번엔 바로 파악했다..

#include <stdexcept>

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;

        Node() : data{}, prev(nullptr), next(nullptr) {

        }

        Node(const T& _data) : data(_data), prev(nullptr), next(nullptr) {

        }
    };

    Node* head;
    Node* tail;
    size_t size;
public:
    DoublyLinkedList() : size(0) {
        head = new Node();
        tail = new Node();
        
        head->next = tail;
        tail->prev = head;
    }

    ~DoublyLinkedList() {
        Node* current = head->next;
        while (current != tail) {
            Node* delete_node = current;
            current = current->next;
            delete delete_node;
        }

        delete head;
        delete tail;
    }

    bool Empty() {
        return size == 0;
    }

    size_t Size() {
        return size;
    }

    // 해당 노드가 결과적으로 해당 인덱스가 되도록 삽입
    bool Push(const int& index, const T& data) {
        if (index < 0 || index > size) {
            return false;
        }

        Node* prev_node = head;
        for (int i = 0; i < index; i++) {
            prev_node = prev_node->next;
        }

        Node* next_node = prev_node->next;

        Node* new_node = new Node(data);
        

        new_node->next = next_node;
        new_node->prev = prev_node;
        next_node->prev = new_node;
        prev_node->next = new_node;

        size++;
        
        return true;
    }

    T Peek(int index) {
        if (index < 0 || index >= size) {
            throw std::out_of_range("배열 인덱스 초과");
        }
        Node* current = head;

        for (int i = 0; i <= index; i++) {
            current = current->next;
        }

        return current->data;
    }

    bool Pop(int index) {
        if (Empty()) {
            return false;
        }
        else if (index < 0 || index >= size) {
            return false;
        }
        
        Node* current = head;
        for(int i = 0; i <= index; i++) {
            current = current->next;
        }

        Node* next_node = current->next;
        Node* prev_node = current->prev;

        next_node->prev = prev_node;
        prev_node->next = next_node;

        size--;

        delete current;

        return true;
        
    }
};

#include <cassert>
#include <iostream>
#include <initializer_list>
#include <string>

// 리스트의 크기, Empty 상태, 각 원소의 값을 검사
template <typename T>
void CheckList(DoublyLinkedList<T>& list,
               std::initializer_list<T> expected) {
    assert(list.Size() == expected.size());
    assert(list.Empty() == (expected.size() == 0));

    int index = 0;

    for (const T& data : expected) {
        assert(list.Peek(index) == data);
        index++;
    }
}

// Peek()의 예외 발생 여부 검사
template <typename T>
void CheckPeekException(DoublyLinkedList<T>& list, int index) {
    bool thrown = false;

    try {
        list.Peek(index);
    }
    catch (const std::out_of_range&) {
        thrown = true;
    }

    assert(thrown);
}

// 1. 초기 상태 테스트
void EmptyTest() {
    DoublyLinkedList<int> list;

    assert(list.Empty());
    assert(list.Size() == 0);

    assert(list.Pop(0) == false);
    assert(list.Pop(-1) == false);

    CheckPeekException(list, 0);
    CheckPeekException(list, -1);

    std::cout << "EmptyTest Success.\n";
}

// 2. 삽입 테스트
void PushTest() {
    DoublyLinkedList<int> list;

    // 빈 리스트에 삽입
    assert(list.Push(0, 10));
    CheckList(list, {10});

    // 맨 뒤 삽입
    assert(list.Push(1, 30));
    CheckList(list, {10, 30});

    // 중간 삽입
    assert(list.Push(1, 20));
    CheckList(list, {10, 20, 30});

    // 맨 앞 삽입
    assert(list.Push(0, 5));
    CheckList(list, {5, 10, 20, 30});

    // 다시 맨 뒤 삽입
    assert(list.Push(4, 40));
    CheckList(list, {5, 10, 20, 30, 40});

    std::cout << "PushTest Success.\n";
}

// 3. 삭제 테스트
void PopTest() {
    DoublyLinkedList<int> list;

    for (int i = 0; i < 5; i++) {
        assert(list.Push(i, (i + 1) * 10));
    }

    CheckList(list, {10, 20, 30, 40, 50});

    // 중간 삭제
    assert(list.Pop(2));
    CheckList(list, {10, 20, 40, 50});

    // 맨 앞 삭제
    assert(list.Pop(0));
    CheckList(list, {20, 40, 50});

    // 맨 뒤 삭제
    assert(list.Pop(2));
    CheckList(list, {20, 40});

    // 원소가 하나만 남는 경우
    assert(list.Pop(0));
    CheckList(list, {40});

    // 마지막 원소 삭제
    assert(list.Pop(0));
    CheckList<int>(list, {});

    std::cout << "PopTest Success.\n";
}

// 4. 유효하지 않은 인덱스 테스트
void InvalidIndexTest() {
    DoublyLinkedList<int> list;

    // 빈 리스트
    assert(list.Push(-1, 10) == false);
    assert(list.Push(1, 10) == false);
    CheckList<int>(list, {});

    assert(list.Push(0, 10));
    assert(list.Push(1, 20));
    assert(list.Push(2, 30));

    // 잘못된 삽입
    assert(list.Push(-1, 100) == false);
    assert(list.Push(4, 100) == false);
    CheckList(list, {10, 20, 30});

    // 잘못된 삭제
    assert(list.Pop(-1) == false);
    assert(list.Pop(3) == false);
    assert(list.Pop(100) == false);
    CheckList(list, {10, 20, 30});

    // 잘못된 접근
    CheckPeekException(list, -1);
    CheckPeekException(list, 3);
    CheckPeekException(list, 100);
    CheckList(list, {10, 20, 30});

    std::cout << "InvalidIndexTest Success.\n";
}

// 5. 삽입과 삭제 혼합 테스트
void MixedTest() {
    DoublyLinkedList<int> list;

    assert(list.Push(0, 10));
    assert(list.Push(1, 20));
    assert(list.Push(2, 30));
    CheckList(list, {10, 20, 30});

    assert(list.Pop(1));
    CheckList(list, {10, 30});

    assert(list.Push(1, 40));
    CheckList(list, {10, 40, 30});

    assert(list.Pop(0));
    CheckList(list, {40, 30});

    assert(list.Push(0, 50));
    CheckList(list, {50, 40, 30});

    assert(list.Pop(2));
    CheckList(list, {50, 40});

    assert(list.Push(2, 60));
    CheckList(list, {50, 40, 60});

    std::cout << "MixedTest Success.\n";
}

// 6. 모든 원소 삭제 후 재사용 테스트
void ReuseTest() {
    DoublyLinkedList<int> list;

    for (int i = 0; i < 10; i++) {
        assert(list.Push(0, i));
        CheckList(list, {i});

        assert(list.Pop(0));
        CheckList<int>(list, {});
    }

    assert(list.Push(0, 100));
    assert(list.Push(1, 200));
    assert(list.Push(1, 300));
    CheckList(list, {100, 300, 200});

    std::cout << "ReuseTest Success.\n";
}

// 7. 다른 자료형 테스트
void TemplateTest() {
    DoublyLinkedList<std::string> list;

    assert(list.Push(0, "Hello"));
    assert(list.Push(1, "World"));
    assert(list.Push(1, "C++"));

    CheckList<std::string>(
        list, {"Hello", "C++", "World"}
    );

    assert(list.Pop(1));

    CheckList<std::string>(
        list, {"Hello", "World"}
    );

    std::cout << "TemplateTest Success.\n";
}

int main() {
    std::cout << "Running EmptyTest...\n";
    EmptyTest();

    std::cout << "Running PushTest...\n";
    PushTest();

    std::cout << "Running PopTest...\n";
    PopTest();

    std::cout << "Running InvalidIndexTest...\n";
    InvalidIndexTest();

    std::cout << "Running MixedTest...\n";
    MixedTest();

    std::cout << "Running ReuseTest...\n";
    ReuseTest();

    std::cout << "Running TemplateTest...\n";
    TemplateTest();

    std::cout << "\nAll Tests Success.\n";

    return 0;
}