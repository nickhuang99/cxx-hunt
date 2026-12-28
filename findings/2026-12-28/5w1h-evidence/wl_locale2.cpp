#include <chrono>
#include <iostream>
#include <locale>
int main() {
    using namespace std::chrono;
    std::cout << "C  : " << weekday_last{Friday} << " | " << weekday{Friday} << '\n';
    std::cout.imbue(std::locale("zh_CN.UTF-8"));
    std::cout << "zh : " << weekday_last{Friday} << " | " << weekday{Friday} << '\n';
}
