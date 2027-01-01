#include <iostream>
#include <stop_token>

int main()
{
    std::stop_source src;
    int calls = 0;

    {
        std::stop_callback cb(src.get_token(), [&calls] { ++calls; });
        std::cout << "callback registered\n";
    }                                          // cb destroyed: deregistered
    src.request_stop();
    std::cout << "callback calls after destruction: " << calls << '\n';
}
