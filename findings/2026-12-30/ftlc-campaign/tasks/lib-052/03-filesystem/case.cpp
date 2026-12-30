// FLAGS: -pthread
#include <filesystem>
#include <iostream>
int main() {
  std::filesystem::path p("/a/b");
  std::cout << p.filename().string() << "\n";
  return 0;
}
