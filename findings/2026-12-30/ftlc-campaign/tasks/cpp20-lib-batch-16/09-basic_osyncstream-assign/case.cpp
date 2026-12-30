#include <syncstream>
#include <sstream>
#include <iostream>
int main(){
  std::ostringstream o1, o2;
  std::osyncstream a(o1), b(o2);
  a << "A"; b << "B";
  b = std::move(a);
  std::cout << "after_assign o1=[" << o1.str() << "] o2=[" << o2.str() << "] a.wrapped_null=" << (a.get_wrapped()==nullptr) << "\n";
  b << "C";
  b.emit();
  std::cout << "o1=[" << o1.str() << "] o2=[" << o2.str() << "] b.good=" << b.good() << "\n";
}
