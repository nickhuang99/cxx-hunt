#include <syncstream>
#include <sstream>
#include <iostream>
#include <memory>
template<class T> struct A : std::allocator<T> {
  using std::allocator<T>::allocator;
  template<class U> struct rebind { using other = A<U>; };
  A() = default;
  template<class U> A(const A<U>&) noexcept {}
};
int main(){
  // osyncstream with a non-default allocator: manipulators must still find the underlying basic_syncbuf
  std::ostringstream out;
  {
    std::basic_osyncstream<char, std::char_traits<char>, A<char>> os(out);
    os << "a" << std::emit_on_flush << std::flush;
    std::cout << "custom_emit_on_flush=[" << out.str() << "]\n";
    os << "b" << std::flush_emit;
    std::cout << "custom_flush_emit=[" << out.str() << "]\n";
  }
  std::ostringstream out2;
  {
    std::basic_osyncstream<char, std::char_traits<char>, A<char>> os(out2);
    os << "c";
    std::cout << "custom_flush_emit2=[" << out2.str() << "]\n";
    os << std::flush_emit;
    std::cout << "custom_flush_emit3=[" << out2.str() << "]\n";
  }
}
