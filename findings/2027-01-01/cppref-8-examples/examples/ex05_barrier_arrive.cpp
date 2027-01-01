#include <barrier>
#include <iostream>

int main()
{
    std::barrier b(2, []() noexcept { std::cout << "phase 1 completion step\n"; });

    auto tok1 = b.arrive();   // expected count 2 -> 1
    std::cout << "arrive() returned\n";
    auto tok2 = b.arrive(1);  // expected count 1 -> 0: completes the phase
    std::cout << "arrive(1) returned\n";
    b.wait(std::move(tok1));
    b.wait(std::move(tok2));
    std::cout << "wait returned\n";
}
