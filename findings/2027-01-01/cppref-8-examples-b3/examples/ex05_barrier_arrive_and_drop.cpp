#include <barrier>
#include <iostream>

int main()
{
    std::barrier b(3, []() noexcept { std::cout << "completion step\n"; });

    b.arrive_and_drop();  // current phase 3 -> 2, and later phases 3 -> 2
    b.arrive_and_drop();  // current phase 2 -> 1, and later phases 2 -> 1
    std::cout << "two participants dropped\n";

    b.arrive_and_wait();  // 1 -> 0: completion step runs; next phase now expects 1
    std::cout << "phase 1 done\n";

    b.arrive_and_wait();  // phase 2 expects 1 -> completes immediately
    std::cout << "phase 2 done\n";
}
