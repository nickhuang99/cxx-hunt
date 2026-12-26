#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    std::cout << weekday_last{Friday} << '\n'   // Fri[last]
              << weekday_last{Monday} << '\n';  // Mon[last]
}
