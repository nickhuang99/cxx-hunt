// N2255/N2984/N3142: Type traits in the standard library (C++11)
// Why: C++11 <type_traits> gives compile-time type classification and
// transformation (is_pod, is_standard_layout, is_trivially_copyable, alignment_of,
// aligned_storage, conditional, decay, common_type, ...) replacing Boost/TR1.
#include <type_traits>
#include <cstdio>
#include <cstddef>
#include <new>
struct Pod { int a; double b; };
struct NotPod { NotPod() {} int a; };
struct Empty {};
struct Align { char c; double d; };
int main(){
  static_assert(std::is_pod<Pod>::value, "Pod is pod");
  static_assert(!std::is_pod<NotPod>::value, "NotPod is not pod");
  static_assert(std::is_standard_layout<Pod>::value, "standard layout");
  static_assert(std::is_trivially_copyable<Pod>::value, "trivially copyable");
  static_assert(std::is_empty<Empty>::value, "empty");
  static_assert(std::alignment_of<Align>::value == std::alignment_of<double>::value, "align");
  static_assert(std::is_same<std::conditional<true, int, double>::type, int>::value, "conditional");
  static_assert(std::is_same<std::decay<const int(&)[3]>::type, const int*>::value, "decay");
  static_assert(std::is_same<std::common_type<int, double>::type, double>::value, "common_type");
  static_assert(std::is_constructible<int, double>::value, "constructible");
  typename std::aligned_storage<sizeof(Pod), std::alignment_of<Pod>::value>::type buf;
  Pod* p = new (&buf) Pod{3, 4.5};
  int empty_sz = sizeof(Empty) > 0;
  std::printf("%d %.1f %d %zu\n", p->a, p->b, empty_sz, sizeof buf);
  return 0;
}
