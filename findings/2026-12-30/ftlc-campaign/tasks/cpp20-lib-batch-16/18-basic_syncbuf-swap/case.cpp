#include <syncstream>
#include <sstream>
#include <iostream>
int main(){
  std::stringbuf sb1, sb2;
  std::syncbuf x(&sb1), y(&sb2);
  x.sputn("xx",2); y.sputn("yy",2);
  x.set_emit_on_sync(true);
  x.swap(y);
  std::cout << "x.w=" << (x.get_wrapped()==&sb2) << " y.w=" << (y.get_wrapped()==&sb1) << "\n";
  x.emit(); y.emit();
  std::cout << "sb1=[" << sb1.str() << "] sb2=[" << sb2.str() << "]\n";
  std::syncbuf z; std::swap(z, x);
  std::cout << "z.w=" << (z.get_wrapped()==&sb1) << " x.w_null=" << (x.get_wrapped()==nullptr) << "\n";
  z.emit();
  std::cout << "sb1=[" << sb1.str() << "]\n";
}
