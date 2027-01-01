#include <iostream>
#include <stop_token>
#include <utility>

int main()
{
    std::stop_source a;                        // (1) new stop-state
    std::stop_source b(std::nostopstate);      // (2) no stop-state
    std::stop_source c = a;                    // (3) shares a's stop-state

    std::cout << std::boolalpha
              << "a: stop_possible=" << a.stop_possible()
              << " stop_requested=" << a.stop_requested() << '\n'
              << "b: stop_possible=" << b.stop_possible() << '\n'
              << "a == c: " << (a.get_token() == c.get_token()) << '\n';

    std::stop_source d = std::move(a);         // (4) takes a's stop-state
    std::cout << "after move: a.stop_possible=" << a.stop_possible()
              << " d == c: " << (d.get_token() == c.get_token()) << '\n';
}
