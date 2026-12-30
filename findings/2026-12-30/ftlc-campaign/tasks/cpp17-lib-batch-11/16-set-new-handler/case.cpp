#include <new>
#include <cstdio>
#include <cstdlib>
#include <type_traits>
static int handler_calls = 0;
static int ok_after_free = 0;
static void* g_reserve = nullptr;
static void retry_handler(){
  ++handler_calls;
  if (g_reserve) { void* p = g_reserve; g_reserve = nullptr; ok_after_free = (p != nullptr); }
  throw std::bad_alloc();
}
int main(){
  std::new_handler init = std::get_new_handler();
  printf("initial_is_null=%d\n", (int)(init == nullptr));
  std::new_handler old = std::set_new_handler(retry_handler);
  printf("returns_old=%d\n", (int)(old == nullptr));
  printf("installed=%d\n", (int)(std::get_new_handler() == &retry_handler));
  bool threw = false;
  try {
    void* p = ::operator new(static_cast<std::size_t>(-1));
    (void)p;
  } catch (const std::bad_alloc&) { threw = true; }
  printf("threw=%d handler_called=%d\n", (int)threw, handler_calls);
  std::new_handler back = std::set_new_handler(nullptr);
  printf("restored=%d now_null=%d\n", (int)(back == &retry_handler), (int)(std::get_new_handler() == nullptr));
  // new_handler type is a function pointer type, noexcept contract of set_new_handler
  static_assert(std::is_same<std::new_handler, void(*)()>::value, "new_handler type");
  static_assert(noexcept(std::set_new_handler(nullptr)), "set_new_handler noexcept");
  static_assert(noexcept(std::get_new_handler()), "get_new_handler noexcept");
  // array new uses the same handler
  handler_calls = 0; threw = false;
  try { void* p = ::operator new[](static_cast<std::size_t>(-1)); (void)p; } catch (const std::bad_alloc&) { threw = true; }
  printf("array_threw=%d handler_calls=%d\n", (int)threw, handler_calls);
  return 0;
}
