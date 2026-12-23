#include <chrono>
#include <iostream>
#include <type_traits>

int main()
{
    using ms = std::chrono::time_point<std::chrono::system_clock, std::chrono::milliseconds>;
    using us = std::chrono::time_point<std::chrono::system_clock, std::chrono::microseconds>;
    using common = std::common_type<ms, us>::type;
    static_assert(std::is_same_v<common, std::chrono::time_point<std::chrono::system_clock, std::chrono::microseconds>>);
    std::cout << std::boolalpha << std::is_same_v<common, us> << '\n';
}
