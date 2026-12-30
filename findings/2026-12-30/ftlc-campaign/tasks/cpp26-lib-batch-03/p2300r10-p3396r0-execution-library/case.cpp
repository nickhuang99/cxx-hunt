#include <execution>
#include <thread>
#include <optional>
#include <tuple>
#include <cstdio>
// P2300R10/P3396R0: execution library (senders/receivers, sync_wait)
int main() {
  auto snd = std::execution::just(42) | std::execution::then([](int x) { return x + 1; });
  auto res = std::this_thread::sync_wait(std::move(snd));
  auto [v] = res.value();
  printf("%d\n", v);
  return 0;
}
