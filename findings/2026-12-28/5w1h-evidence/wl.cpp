#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
 std::cout << weekday{Friday} << '\n';
 std::cout << weekday_last{Friday} << '\n';
 std::cout << weekday{8} << '|' << weekday_last{weekday{8}} << '\n'; }
