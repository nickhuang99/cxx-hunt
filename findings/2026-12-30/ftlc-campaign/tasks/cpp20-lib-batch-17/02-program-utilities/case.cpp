// Program support utilities (<cstdlib>/<csignal>, utility/program) — -std=c++20
// atexit order (LIFO), quick_exit + at_quick_exit, signal/raise, getenv, exit status.
#include <cstdlib>
#include <csignal>
#include <iostream>
#include <string>
static void h1() { std::cout << "atexit1\n"; }
static void h2() { std::cout << "atexit2\n"; }
static void q1() { std::cout << "quick1\n"; }
static void onsig(int) { std::cout << "sig=" << 1 << "\n"; }
int main() {
  std::atexit(h1);
  std::atexit(h2);
  std::at_quick_exit(q1);
  std::signal(SIGINT, onsig);
  std::raise(SIGINT);
  const char* e = std::getenv("FTLC_NOCACHE");
  std::cout << "env_set=" << (e ? 1 : 0) << "\n";
  std::cout << "exit_succ=" << (EXIT_SUCCESS == 0 ? 1 : 0) << "\n";
  std::cout << "exit_fail=" << (EXIT_FAILURE != 0 ? 1 : 0) << "\n";
  std::cout << "before_exit\n";
  std::exit(0);
  std::cout << "unreachable\n";
}
