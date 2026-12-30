#include <regex>
#include <iostream>
int main() {
  try { std::regex re("(unbalanced"); std::cout << "ok?\n"; return 1; }
  catch (const std::regex_error& e) { std::cout << e.code() << " " << (e.what() != nullptr) << "\n"; return 0; }
}
