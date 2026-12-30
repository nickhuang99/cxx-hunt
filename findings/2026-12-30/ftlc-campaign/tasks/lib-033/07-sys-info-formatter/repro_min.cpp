// C++20 [time.format] std::formatter<std::chrono::sys_info> is required
#include <chrono>
#include <format>
#include <string>
int main(){ std::chrono::sys_info si{}; std::string s = std::format("{}", si); return 0; }
