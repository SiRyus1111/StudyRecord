// 이진 탐색 트리

// 구현할 연산 : 삽입, 삭제, 조회.

// 조회(Get())
// 루트 노드부터 이분탐색마냥 내려가며 빈 노드가 나왔을 때 해당 노드의 value를 반환함.

// 삽입(Push())
// 루트 노드부터 이분탐색마냥 내려가며 빈 노드가 나왔을 때 해당 노드에 값을 넣음.

// 삭제(Pop())
// 루트 노드부터 이분탐색마냥 내려가며 삭제할 노드의 자식에 따라 다른 처리를 함.
// 1. 자식이 없을 경우 : 그냥 삭제
// 2. 자식이 하나일 경우 : 해당 자식을 해당 노드로 설정
// 3. 자식이 두 개일 경우 : 해당 노드의 key와 가장 가까운 key를 가진 노드를 해당 노드로 설정 후 삭제

// 디버깅 포인트 : Pop()에서 자식 노드가 두 개인 경우를 다룰 때 
// 자식 노드를 부모 노드에 연결하는 동작을 하지 않음.
// 이진 탐색 트리의 삭제는 노드를 삭제했을 경우 자식 노드(서브트리)를 부모 노드에 연결을 해주어야 함.

// 애초에 부모 노드에 자식 노드를 새로 연결하는 동작이 필요할 때는,
// 재귀로 Node*를 반환시켜서 자식 노드(서브트리)를 반환값으로 정하고,
// 부모 노드에서는 그 서브트리를 자식 노드로 삼는 식으로 코드를 짜면 됨.

// 디버깅 후 테스트 결과 : ALL TESTS PASSED!

template <typename K, typename V>
class BinarySearchTree {
private:
    struct Node {
        K key;
        V value;
        Node* left;
        Node* right;
        
        Node(const K& _key, const V& _value) 
        : key(_key), value(_value), left(nullptr), right(nullptr) {

        }
    };

    Node* root_node;

    V& Get(const K& key, Node* node) {
        if (node == nullptr) {
            throw "해당 키 존재하지 않음";
        }
        
        else if (node->key > key) {
            return Get(key, node->left);
        }
        else if (node->key < key) {
            return Get(key, node->right);
        }
        return node->value;
    }

    Node* Push(const K& key, const V& value, Node* node) {
        if (node == nullptr) {
            return new Node(key, value);
        }

        if (node->key > key) {
            node->left = Push(key, value, node->left);
        }
        else if (node->key < key) {
            node->right = Push(key, value, node->right);
        }

        return node;
    }

    Node* FindMaxNode(Node* root) {
        Node* current = root;
        while (current->right != nullptr) {
            current = current->right;
        }

        return current;
    }

    Node* Pop(const K& key, Node* node) {
        if (node == nullptr) {
            throw "해당 키 존재하지 않음";
        }

        if (node->key > key) {
            node->left = Pop(key, node->left);
        }
        else if (node->key < key) {
            node->right = Pop(key, node->right);
        }
        else if (node->key == key) {
            if (node->left == nullptr) {
                Node* child_node = node->right;
                delete node;
                return child_node;
            }
            if (node->right == nullptr) {
                Node* child_node = node->left;
                delete node;
                return child_node;
            }

            Node* left_max_node = FindMaxNode(node->left);
            node->key = left_max_node->key;
            node->value = left_max_node->value;
            node->left = Pop(left_max_node->key, node->left);
        }

        return node;
    }

public:
    BinarySearchTree() : root_node(nullptr) {

    }
    V& Get(const K& key) {
        return Get(key, root_node);
    }

    void Push(const K& key, const V& value) {
        root_node = Push(key, value, root_node);

        return;
    }

    void Pop(const K& key) {
        root_node = Pop(key, root_node);

        return;
    }
};

#include <iostream>
#include <string>
#include <cassert>

using BST = BinarySearchTree<int, std::string>;

// 해당 키가 존재하지 않는지 검사
void CheckNotFound(BST& tree, int key) {
    bool thrown = false;

    try {
        tree.Get(key);
    }
    catch (const char*) {
        thrown = true;
    }

    assert(thrown);
}

// 1. 빈 트리 조회
void TestEmpty() {
    BST tree;

    CheckNotFound(tree, 10);

    std::cout << "[PASS] TestEmpty\n";
}

// 2. 기본 삽입 및 조회
void TestPushAndGet() {
    BST tree;

    tree.Push(50, "A");
    tree.Push(30, "B");
    tree.Push(70, "C");
    tree.Push(20, "D");
    tree.Push(40, "E");
    tree.Push(60, "F");
    tree.Push(80, "G");

    assert(tree.Get(50) == "A");
    assert(tree.Get(30) == "B");
    assert(tree.Get(70) == "C");
    assert(tree.Get(20) == "D");
    assert(tree.Get(40) == "E");
    assert(tree.Get(60) == "F");
    assert(tree.Get(80) == "G");

    CheckNotFound(tree, 100);

    std::cout << "[PASS] TestPushAndGet\n";
}

// 3. 중복 키 삽입
void TestDuplicateKey() {
    BST tree;

    tree.Push(50, "Original");
    tree.Push(50, "Duplicate");

    assert(tree.Get(50) == "Original");

    std::cout << "[PASS] TestDuplicateKey\n";
}

// 4. Get()의 참조 반환 검사
void TestReference() {
    BST tree;

    tree.Push(50, "Before");
    tree.Get(50) = "After";

    assert(tree.Get(50) == "After");

    std::cout << "[PASS] TestReference\n";
}

// 5. 루트 노드 하나만 존재할 때 삭제
void TestPopOnlyRoot() {
    BST tree;

    tree.Push(50, "A");
    tree.Pop(50);

    CheckNotFound(tree, 50);

    // 삭제 후 다시 삽입
    tree.Push(30, "B");
    assert(tree.Get(30) == "B");

    std::cout << "[PASS] TestPopOnlyRoot\n";
}

// 6. 왼쪽 리프 노드 삭제
void TestPopLeftLeaf() {
    BST tree;

    tree.Push(50, "A");
    tree.Push(30, "B");
    tree.Push(70, "C");

    tree.Pop(30);

    CheckNotFound(tree, 30);
    assert(tree.Get(50) == "A");
    assert(tree.Get(70) == "C");

    std::cout << "[PASS] TestPopLeftLeaf\n";
}

// 7. 오른쪽 리프 노드 삭제
void TestPopRightLeaf() {
    BST tree;

    tree.Push(50, "A");
    tree.Push(30, "B");
    tree.Push(70, "C");

    tree.Pop(70);

    CheckNotFound(tree, 70);
    assert(tree.Get(50) == "A");
    assert(tree.Get(30) == "B");

    std::cout << "[PASS] TestPopRightLeaf\n";
}

// 8. 왼쪽 자식만 존재하는 노드 삭제
void TestPopWithLeftChild() {
    BST tree;

    tree.Push(50, "A");
    tree.Push(30, "B");
    tree.Push(20, "C");

    tree.Pop(30);

    CheckNotFound(tree, 30);
    assert(tree.Get(50) == "A");
    assert(tree.Get(20) == "C");

    std::cout << "[PASS] TestPopWithLeftChild\n";
}

// 9. 오른쪽 자식만 존재하는 노드 삭제
void TestPopWithRightChild() {
    BST tree;

    tree.Push(50, "A");
    tree.Push(30, "B");
    tree.Push(40, "C");

    tree.Pop(30);

    CheckNotFound(tree, 30);
    assert(tree.Get(50) == "A");
    assert(tree.Get(40) == "C");

    std::cout << "[PASS] TestPopWithRightChild\n";
}

// 10. 자식이 하나인 루트 노드 삭제
void TestPopRootWithOneChild() {
    BST tree;

    tree.Push(50, "A");
    tree.Push(70, "B");
    tree.Push(80, "C");

    tree.Pop(50);

    CheckNotFound(tree, 50);
    assert(tree.Get(70) == "B");
    assert(tree.Get(80) == "C");

    std::cout << "[PASS] TestPopRootWithOneChild\n";
}

// 11. 자식이 두 개인 노드 삭제
void TestPopWithTwoChildren() {
    BST tree;

    tree.Push(50, "A");
    tree.Push(30, "B");
    tree.Push(70, "C");
    tree.Push(20, "D");
    tree.Push(40, "E");

    tree.Pop(30);

    CheckNotFound(tree, 30);
    assert(tree.Get(50) == "A");
    assert(tree.Get(70) == "C");
    assert(tree.Get(20) == "D");
    assert(tree.Get(40) == "E");

    std::cout << "[PASS] TestPopWithTwoChildren\n";
}

// 12. 자식이 두 개인 루트 노드 삭제
void TestPopRootWithTwoChildren() {
    BST tree;

    tree.Push(50, "A");
    tree.Push(30, "B");
    tree.Push(70, "C");
    tree.Push(20, "D");
    tree.Push(40, "E");
    tree.Push(60, "F");
    tree.Push(80, "G");
    tree.Push(35, "H");

    tree.Pop(50);

    CheckNotFound(tree, 50);
    assert(tree.Get(30) == "B");
    assert(tree.Get(70) == "C");
    assert(tree.Get(20) == "D");
    assert(tree.Get(40) == "E");
    assert(tree.Get(60) == "F");
    assert(tree.Get(80) == "G");
    assert(tree.Get(35) == "H");

    std::cout << "[PASS] TestPopRootWithTwoChildren\n";
}

// 13. 존재하지 않는 키 삭제
void TestPopNotFound() {
    BST tree;

    tree.Push(50, "A");
    tree.Push(30, "B");

    bool thrown = false;

    try {
        tree.Pop(10);
    }
    catch (const char*) {
        thrown = true;
    }

    assert(thrown);

    // 삭제 실패 후에도 기존 데이터가 유지되는지 검사
    assert(tree.Get(50) == "A");
    assert(tree.Get(30) == "B");

    std::cout << "[PASS] TestPopNotFound\n";
}

// 14. 모든 노드 삭제
void TestPopAll() {
    BST tree;

    int keys[] = {50, 30, 70, 20, 40, 60, 80};

    for (int key : keys) {
        tree.Push(key, std::to_string(key));
    }

    for (int key : keys) {
        tree.Pop(key);
        CheckNotFound(tree, key);
    }

    for (int key : keys) {
        CheckNotFound(tree, key);
    }

    tree.Push(100, "New");
    assert(tree.Get(100) == "New");

    std::cout << "[PASS] TestPopAll\n";
}

int main() {
    std::cout << std::unitbuf;

    TestEmpty();
    TestPushAndGet();
    TestDuplicateKey();
    TestReference();

    TestPopOnlyRoot();
    TestPopLeftLeaf();
    TestPopRightLeaf();

    TestPopWithLeftChild();
    TestPopWithRightChild();
    TestPopRootWithOneChild();

    TestPopWithTwoChildren();
    TestPopRootWithTwoChildren();

    TestPopNotFound();
    TestPopAll();

    std::cout << "\nALL TESTS PASSED!\n";

    return 0;
}