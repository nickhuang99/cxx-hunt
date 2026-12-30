#include <sstream>
#include <iostream>
#include <string>
#include <string_view>
#include <type_traits>
int main(){
  std::stringbuf b(std::ios_base::out);
  b.sputn("hello", 5);
  std::string_view v = b.view();
  std::cout << "v=[" << v << "] size=" << v.size() << " eq=" << (b.view()==b.str()) << '\n';
  static_assert(std::is_same_v<decltype(b.view()), std::string_view>);
  static_assert(noexcept(b.view()));
  b.sputn(" world", 6);
  std::cout << "after_more=[" << b.view() << "] sz=" << b.view().size() << '\n';
  // in|out stringstream view after read
  std::istringstream is("abc");
  std::cout << "isview=[" << is.view() << "] eq_str=" << (is.view()==is.str()) << '\n';
  std::wstringbuf wb(std::ios_base::out);
  wb.sputn(L"wide", 4);
  std::wstring_view wv = wb.view();
  std::cout << "wv_size=" << wv.size() << " w0=" << (int)wv[0] << '\n';
}
