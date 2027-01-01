#include <iostream>
#include <stop_token>

int main()
{
    std::stop_source src;
    std::cout << std::boolalpha
              << "before request_stop: stop_requested = " << src.stop_requested() << '\n';
    src.request_stop();
    std::cout << "after  request_stop: stop_requested = " << src.stop_requested() << '\n';

    std::stop_source empty(std::nostopstate);
    std::cout << "no stop-state: stop_requested = " << empty.stop_requested() << '\n';
}
