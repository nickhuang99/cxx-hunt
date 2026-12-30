// C++20 [time.format]/[chrono.sysinfo] std::formatter<std::chrono::local_info> is required
#include <chrono>
#include <format>
#include <string>
int main(){ std::chrono::local_info li{}; std::string s = std::format("{}", li); return 0; }
