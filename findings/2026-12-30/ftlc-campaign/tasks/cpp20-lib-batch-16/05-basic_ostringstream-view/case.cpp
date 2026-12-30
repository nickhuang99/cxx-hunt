#include <sstream>
#include <iostream>
#include <string_view>
int main(){
  std::stringstream buf1;
  buf1 << 69;
  int n = 0;
  buf1 >> n;
  std::cout << "1) [" << buf1.view() << "] n=" << n << '\n';
  std::ostringstream buf2("test", std::ios_base::ate);
  buf2 << '1';
  std::cout << "2) [" << buf2.view() << "]\n";
  std::istringstream inbuf("-42");
  inbuf >> n;
  std::cout << "3) [" << inbuf.view() << "] n=" << n << '\n';
  // view reflects later modifications (not a snapshot)
  std::ostringstream o;
  o << "ab";
  std::string_view v = o.view();
  o << "cd";
  std::cout << "4) v=[" << v << "] now=[" << o.view() << "] size=" << o.view().size() << '\n';
  // const stream can view
  const std::ostringstream& co = o;
  std::cout << "5) const=[" << co.view() << "]\n";
  // view() equals rdbuf()->view()
  std::cout << "6) eq=" << (o.view() == o.rdbuf()->view()) << '\n';
}
