#include <atomic>
#include <iostream>

int main()
{
    std::atomic<int> x{5};
    std::cout << "before: " << x.load() << '\n';
    const int prev = x.fetch_max(9);
    std::cout << "prev: " << prev << " after: " << x.load() << '\n';
    const int prev2 = x.fetch_min(4);
    std::cout << "prev: " << prev2 << " after: " << x.load() << '\n';
}
