#include <chrono>
#include <format>
#include <iostream>
int main(){ std::cout << std::format("{:%b}", std::chrono::day{15}) << '\n'; }
