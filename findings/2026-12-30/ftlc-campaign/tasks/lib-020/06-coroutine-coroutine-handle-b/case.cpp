// coroutine/coroutine_handle (2nd page row) — erased handle <void>, null comparison, ordering, std::hash
#include <coroutine>
#include <functional>
#include <cstdio>
int main() {
  std::coroutine_handle<> null_h{};
  std::coroutine_handle<> noop = std::noop_coroutine();
  auto hash_noop = std::hash<std::coroutine_handle<>>{}(noop);
  auto hash_again = std::hash<std::coroutine_handle<>>{}(std::noop_coroutine());
  bool eq_null = (null_h == nullptr);
  bool neq_null = (noop != nullptr);
  bool lt = (null_h < noop) != (noop < null_h);   // operator<=> ordering
  std::printf("null_bool=%d eq_null=%d neq_null=%d hash_same=%d ordered=%d\n",
              (int)bool(null_h), (int)eq_null, (int)neq_null,
              (int)(hash_noop == hash_again), (int)lt);
  return (eq_null && neq_null && hash_noop == hash_again) ? 0 : 1;
}
