#include <atomic>
#include <iostream>

int main()
{
    std::atomic<double> x{4.0};
    double old = x.fetch_min(2.0);
    std::cout << "old: " << old << ", now: " << x.load() << '\n';
    old = x.fetch_min(7.0);
    std::cout << "old: " << old << ", now: " << x.load() << '\n';
}
