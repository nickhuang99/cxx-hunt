// coroutine/noop_coroutine — returns a noop coroutine handle usable as a continuation sentinel
#include <coroutine>
#include <cstdio>
int main() {
  std::coroutine_handle<> n = std::noop_coroutine();
  std::coroutine_handle<> n2 = std::noop_coroutine();
  bool nonnull = n.address() != nullptr;
  bool same = (n == n2);
  n.resume();          // no-op: must not crash
  std::printf("nonnull=%d stable=%d still=%d\n", (int)nonnull, (int)same, (int)(bool)n);
  return (nonnull && same) ? 0 : 1;
}
