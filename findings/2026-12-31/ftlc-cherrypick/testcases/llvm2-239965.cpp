#include <format>

int main() {
  auto s1 = std::format(std::runtime_format("{:<{}}"), "x", 1); // ok
  auto s2 = std::format("{{}}", "x", 1); // ok
  auto s3 = std::format("{:<{}}", "x", 1); // fails
  return 0;
}
