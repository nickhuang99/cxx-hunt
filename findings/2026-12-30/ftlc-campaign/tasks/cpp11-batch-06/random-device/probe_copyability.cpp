#include <random>
#include <type_traits>
int main(){
  static_assert(!std::is_copy_constructible<std::random_device>::value, "random_device must not be copy constructible");
  static_assert(!std::is_copy_assignable<std::random_device>::value, "random_device must not be copy assignable");
  return 0;
}
