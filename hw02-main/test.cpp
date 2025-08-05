#include <iostream>
#include <memory>

struct Node {
    std::shared_ptr<Node> next;
    std::shared_ptr<Node> prev;
    int value;

    Node(int val) : value(val) {}

    void insert(int val) {
        auto node = std::make_shared<Node>(val);
        node->next = next;
        node->prev = prev;
        if (prev)
            prev->next = node;
        if (next)
            next->prev = node;
    }

    void erase() {
        if (prev)
            prev->next = next;
        if (next)
            next->prev = prev;
    }

    ~Node() {
        std::cout << "~Node() with value: " << value << std::endl;
    }
};

int main() {
    auto A = std::make_shared<Node>(1);
    auto B = std::make_shared<Node>(2);
    auto C = std::make_shared<Node>(3);

    // 构建链表 A <-> B <-> C
    A->next = B;
    B->prev = A;
    B->next = C;
    C->prev = B;

    std::cout << "Before erase, A use count: " << A.use_count() << std::endl;
    std::cout << "Before erase, A->pre use count: " << A->prev.use_count() << std::endl;
    std::cout << "Before erase, A->next use count: " << A->next.use_count() << std::endl;
    std::cout << "Before erase, B use count: " << B.use_count() << std::endl;
    std::cout << "Before erase, B->pre use count: " << B->prev.use_count() << std::endl;
    std::cout << "Before erase, B->next use count: " << B->next.use_count() << std::endl;
    std::cout << "Before erase, C use count: " << C.use_count() << std::endl;
    std::cout << "Before erase, C->pre use count: " << C->prev.use_count() << std::endl;
    std::cout << "Before erase, C->next use count: " << C->next.use_count() << std::endl;


    // 移除节点 B
    B->erase();

    std::cout << "After erase, A use count: " << A.use_count() << std::endl;
    std::cout << "After erase, A->pre use count: " << A->prev.use_count() << std::endl;
    std::cout << "After erase, A->next use count: " << A->next.use_count() << std::endl;
    std::cout << "After erase, B use count: " << B.use_count() << std::endl;
    std::cout << "After erase, B->pre use count: " << B->prev.use_count() << std::endl;
    std::cout << "After erase, B->next use count: " << B->next.use_count() << std::endl;
    std::cout << "After erase, C use count: " << C.use_count() << std::endl;
    std::cout << "After erase, C->pre use count: " << C->prev.use_count() << std::endl;
    std::cout << "After erase, C->next use count: " << C->next.use_count() << std::endl;
    std::cout <<__cplusplus<<'\n';

    return 0;
}