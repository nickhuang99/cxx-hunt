#include <memory_resource>
#include <memory>
#include <iostream>
#include <string>
struct S { int* state; explicit S(int* p) : state(p) { *state = 1; } ~S() { *state = 2; } };
int main(){
  // C++20: polymorphic_allocator::destroy(U* p) is deprecated (LWG 3036) but still present until C++26
  std::pmr::monotonic_buffer_resource res;
  std::pmr::polymorphic_allocator<S> alloc(&res);
  int state = 0;
  S* obj = alloc.new_object<S>(&state);   // C++20 new_object
  std::cout << "live=" << state << "|";
  alloc.destroy(obj);                       // the feature under test
  std::cout << "dead=" << state << "|";
  // boundary: allocator_traits<polymorphic_allocator<S>>::destroy must reach the same member
  int state2 = 0;
  S* obj2 = alloc.allocate_object<S>(1);
  std::construct_at(obj2, &state2);
  std::allocator_traits<std::pmr::polymorphic_allocator<S>>::destroy(alloc, obj2);
  std::cout << "traits=" << state2 << "|";
  // boundary: value type is irrelevant to destroy (it is a member template on U)
  int state3 = 0;
  S* obj3 = alloc.new_object<S>(&state3);
  std::pmr::polymorphic_allocator<int>().destroy(obj3);
  std::cout << "upt=" << state3 << "|";
  std::cout << "\n";
}
