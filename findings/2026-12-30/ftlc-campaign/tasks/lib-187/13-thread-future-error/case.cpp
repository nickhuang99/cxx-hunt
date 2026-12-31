#include <future>
#include <system_error>
#include <iostream>
int main() {
  std::promise<int> p;
  std::future<int> f = p.get_future();
  bool threw = false;
  try { f.get(); } catch (const std::future_error& e) {
    threw = (e.code() == std::make_error_code(std::future_errc::no_state));
    std::cout << threw << " " << (std::string(e.what()).size() > 0) << "\n";
  }
  return threw ? 0 : 1;
}
