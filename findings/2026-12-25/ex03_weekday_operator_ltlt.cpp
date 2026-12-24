#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;

    std::cout << weekday{0} << '\n'
              << weekday{3} << '\n'
              << weekday{10} << '\n';
}
