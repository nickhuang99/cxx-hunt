#include <chrono>
#include <cstdio>
#include <iostream>
#include <locale>
int main(){
    using namespace std::chrono;
    std::cout << "C locale  : " << weekday_last{Friday} << '\n';
    try {
        std::locale::global(std::locale("zh_CN.UTF-8"));
        std::cout << "zh_CN     : " << weekday_last{Friday} << '\n';
        std::cout << "weekday   : " << weekday{Friday} << '\n';
    } catch (const std::exception& e) { std::cout << "locale error: " << e.what() << '\n'; }
}
