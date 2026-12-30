// coroutine/noop_coroutine_promise — the (empty) promise type of noop coroutines and its handle alias
#include <coroutine>
#include <type_traits>
#include <cstdio>
int main() {
  static_assert(std::is_empty_v<std::noop_coroutine_promise>);
  static_assert(std::is_default_constructible_v<std::noop_coroutine_promise>);
  static_assert(std::is_same_v<std::noop_coroutine_handle,
                               std::coroutine_handle<std::noop_coroutine_promise>>);
  std::noop_coroutine_promise p{};
  (void)p;
  std::noop_coroutine_handle h = std::noop_coroutine();   // a handle referring to the noop coroutine
  std::coroutine_handle<> erased = h;                     // [coroutine.handle.noop.conv]
  std::noop_coroutine_promise& pr = h.promise();           // [coroutine.handle.noop.promise]
  bool ok = (erased.address() == h.address()) && (&pr != nullptr) && !h.done()
            && (h.address() != nullptr);
  std::printf("addr_eq=%d done=%d nonnull=%d\n",
              (int)(erased.address() == h.address()), (int)h.done(),
              (int)(h.address() != nullptr));
  return ok ? 0 : 1;
}
