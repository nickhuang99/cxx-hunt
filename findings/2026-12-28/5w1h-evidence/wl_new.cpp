#include <chrono>
#include <iostream>

int main() {
    using namespace std::chrono;
    std::cout << weekday{Friday} << '\n'          // Fri: no "[last]" suffix
              << weekday_last{Friday} << '\n'     // Fri[last]: the last Friday of a month
              << weekday{8} << '|' << weekday_last{weekday{8}} << '\n';  // invalid value
}
