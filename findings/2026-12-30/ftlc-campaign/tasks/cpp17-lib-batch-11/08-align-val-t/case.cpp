#include <new>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <type_traits>
struct alignas(64) A64 { int x; };
struct alignas(128) A128 { double d; };
static int aligned_new_calls = 0, aligned_delete_calls = 0;
void* operator new(std::size_t n, std::align_val_t al){
  ++aligned_new_calls;
  std::size_t a = static_cast<std::size_t>(al);
  void* p = nullptr;
  if (posix_memalign(&p, a < sizeof(void*) ? sizeof(void*) : a, n)) throw std::bad_alloc();
  return p;
}
void operator delete(void* p, std::align_val_t) noexcept { ++aligned_delete_calls; std::free(p); }
void operator delete(void* p, std::size_t, std::align_val_t) noexcept { ++aligned_delete_calls; std::free(p); }
int main(){
  static_assert(std::is_enum<std::align_val_t>::value, "enum");
  static_assert(std::is_same<std::underlying_type<std::align_val_t>::type, std::size_t>::value, "size_t underlying");
  static_assert(!std::is_convertible<std::size_t, std::align_val_t>::value, "scoped enum, no implicit conv");
  static_assert(sizeof(std::align_val_t) == sizeof(std::size_t), "size");
  printf("default_new_align=%zu cpp_aligned_new=%ld\n", (std::size_t)__STDCPP_DEFAULT_NEW_ALIGNMENT__, (long)__cpp_aligned_new);
  printf("before=%d %d\n", aligned_new_calls, aligned_delete_calls);
  A64* a = new A64{7};
  bool ok1 = (reinterpret_cast<std::uintptr_t>(a) % 64) == 0;
  printf("A64 calls=%d addr_ok=%d x=%d\n", aligned_new_calls, (int)ok1, a->x);
  delete a;
  printf("del_calls=%d\n", aligned_delete_calls);
  A128* arr = new A128[2];
  bool ok2 = (reinterpret_cast<std::uintptr_t>(arr) % 128) == 0;
  printf("A128[] calls=%d addr_ok=%d\n", aligned_new_calls, (int)ok2);
  delete[] arr;
  int* plain = new int(3);            // default alignment -> NOT the align_val_t overload
  int c_after_plain = aligned_new_calls;
  delete plain;
  printf("plain_not_aligned=%d\n", (int)(c_after_plain == aligned_new_calls));
  void* raw = ::operator new(16, std::align_val_t{32});
  printf("direct_ok=%d aligned=%d\n", (int)(raw != nullptr), (int)(reinterpret_cast<std::uintptr_t>(raw) % 32 == 0));
  ::operator delete(raw, std::align_val_t{32});
  return 0;
}
