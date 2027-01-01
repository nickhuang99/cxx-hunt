#include <iostream>
#include <stop_token>

int main()
{
    std::stop_source src;
    std::cout << std::boolalpha
              << "default-constructed: stop_possible = " << src.stop_possible() << '\n';
    src.request_stop();
    std::cout << "after request_stop:  stop_possible = " << src.stop_possible() << '\n';

    std::stop_source empty(std::nostopstate);
    std::cout << "no stop-state:       stop_possible = " << empty.stop_possible() << '\n';
}
