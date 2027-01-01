#include <future>
#include <iostream>
#include <string>
#include <utility>

int main()
{
    std::promise<int> p1;                 // (1) default: empty shared state
    std::promise<std::string> p2;         // (1)
    std::promise<int> p3(std::move(p1));  // (3) move: p1 loses the shared state

    p3.set_value(42);
    std::cout << "p3 set 42\n";
    try {
        p1.set_value(1);                  // p1 no longer has a shared state -> throws
    } catch (const std::future_error& e) {
        std::cout << "p1 after move: " << e.what() << '\n';
    }
}
