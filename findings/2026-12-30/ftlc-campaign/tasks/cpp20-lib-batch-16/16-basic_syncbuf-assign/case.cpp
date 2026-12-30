#include <syncstream>
#include <sstream>
#include <iostream>
int main(){
  std::stringbuf sb;
  std::syncbuf a(&sb);
  a.sputn("hello",5);
  std::syncbuf b(std::move(a));
  std::cout << "a_null=" << (a.get_wrapped()==nullptr) << " b.w=" << (b.get_wrapped()==&sb) << " sb=[" << sb.str() << "]\n";
  b.emit();
  std::cout << "sb=[" << sb.str() << "]\n";
  // move assign: lhs emits first
  std::stringbuf s1, s2;
  std::syncbuf c(&s1), d(&s2);
  c.sputn("cc",2); d.sputn("dd",2);
  c = std::move(d);
  std::cout << "s1=[" << s1.str() << "] d_null=" << (d.get_wrapped()==nullptr) << " c.w2=" << (c.get_wrapped()==&s2) << "\n";
  c.emit();
  std::cout << "s2=[" << s2.str() << "]\n";
}
