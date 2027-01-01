#include <atomic>
#include <iostream>

int main()
{
    std::atomic<double> x{1.5};
    double old = x.fetch_max(2.5);
    std::cout << "old: " << old << ", now: " << x.load() << '\n';
    old = x.fetch_max(0.5);
    std::cout << "old: " << old << ", now: " << x.load() << '\n';
}
