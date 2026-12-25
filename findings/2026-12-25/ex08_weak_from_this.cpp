#include <iostream>
#include <memory>

struct Node : std::enable_shared_from_this<Node>
{
    int id = 0;
};

int main()
{
    auto node = std::make_shared<Node>();
    node->id = 42;

    std::weak_ptr<Node> w = node->weak_from_this();
    std::cout << "expired: " << w.expired() << '\n';
    if (auto p = w.lock())
        std::cout << "id: " << p->id << '\n';

    node.reset();
    std::cout << "expired: " << w.expired() << '\n';
}
