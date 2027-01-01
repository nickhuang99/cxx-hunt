#include <barrier>
#include <iostream>

int main()
{
    std::barrier b(2, []() noexcept { std::cout << "completion step\n"; });

    auto tok1 = b.arrive();   // count 2 -> 1
    std::cout << "first arrive\n";
    auto tok2 = b.arrive();   // count 1 -> 0: runs the completion step
    std::cout << "second arrive\n";

    b.wait(std::move(tok2));  // already completed: returns immediately
    std::cout << "wait(tok2) returned\n";
    b.wait(std::move(tok1));  // also the current phase: returns immediately
    std::cout << "wait(tok1) returned\n";
}
