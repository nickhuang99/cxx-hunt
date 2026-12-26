#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    const weekday_last friday{Friday};
    const month_weekday_last mwl{December, friday};
    std::cout << mwl << '\n';   // Dec/Fri[last]
}
