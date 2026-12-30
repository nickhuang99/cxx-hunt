#include <syncstream>
#include <sstream>
#include <iostream>
#include <memory>
template<class T> struct MyAlloc : std::allocator<T> {
  using std::allocator<T>::allocator;
  template<class U> struct rebind { using other = MyAlloc<U>; };
  MyAlloc() = default;
  template<class U> MyAlloc(const MyAlloc<U>&) noexcept {}
  using propagate_on_container_move_assignment = std::false_type;
  using propagate_on_container_swap = std::false_type;
};
int main(){
  MyAlloc<char> a1, a2;
  std::stringbuf sb;
  std::syncbuf x(&sb, a1);
  std::cout << "alloc_w=" << (x.get_wrapped()==&sb) << "\n";
  std::syncbuf y(&sb, a2);
  x.sputn("aa",2);
  y.sputn("bb",2);
  // same-type allocator is always equal (std::allocator) — use is_always_equal? MyAlloc has no operator==; allocator_traits uses is_always_equal default true for empty? test only construction/move assign
  y = std::move(x);
  std::cout << "after_move_assign got=[" << sb.str() << "] x_null=" << (x.get_wrapped()==nullptr) << "\n";
  y.emit();
  std::cout << "after_emit got=[" << sb.str() << "]\n";
  std::syncbuf z(std::move(y));
  std::cout << "z_w=" << (z.get_wrapped()==&sb) << " y_null=" << (y.get_wrapped()==nullptr) << "\n";
  z.emit();
}
