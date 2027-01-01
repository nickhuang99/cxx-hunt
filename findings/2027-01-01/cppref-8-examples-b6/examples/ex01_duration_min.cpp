#include <chrono>
#include <iostream>
#include <limits>

int main()
{
    using namespace std::chrono;

    milliseconds lo = milliseconds::min();
    milliseconds hi = milliseconds::max();
    std::cout << "milliseconds::min() = " << lo.count()
              << " (== numeric_limits<rep>::min(): "
              << (lo.count() == std::numeric_limits<long>::min() ? "true" : "false") << ")\n";
    std::cout << "milliseconds::max() = " << hi.count()
              << " (== numeric_limits<rep>::max(): "
              << (hi.count() == std::numeric_limits<long>::max() ? "true" : "false") << ")\n";
    std::cout << "min() < max(): " << std::boolalpha << (lo < hi) << '\n';
}
