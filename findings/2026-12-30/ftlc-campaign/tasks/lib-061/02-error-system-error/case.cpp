#include <system_error>
#include <iostream>
int main() {
  std::error_code ec = std::make_error_code(std::errc::no_such_file_or_directory);
  std::system_error se(ec, "ctx");
  bool ok = se.code() == ec && se.what() != nullptr;
  std::cout << ok << " " << se.code().value() << "\n";
  return ok ? 0 : 1;
}
