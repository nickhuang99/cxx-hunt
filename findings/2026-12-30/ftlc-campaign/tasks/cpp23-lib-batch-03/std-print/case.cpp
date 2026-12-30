// P2093R14 / P2539R4 Formatted output <print>: std::print / std::println / std::vprint_unicode
#include <print>
#include <string>
#include <format>
int main(){
  std::print("hi {}\n", 42);
  std::println("{} {}", std::string("abc"), 3.5);
  std::println("plain");
  return 0;
}
