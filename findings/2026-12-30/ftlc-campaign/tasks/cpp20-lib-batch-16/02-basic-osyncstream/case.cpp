#include <syncstream>
#include <sstream>
#include <iostream>
int main(){
  std::ostringstream out;
  {
    std::osyncstream os(out);
    os << "Hello, " << 42;
    std::cout << "inside=[" << out.str() << "]\n";
    os << '\n';
  }
  std::cout << "after=[" << out.str() << "]\n";
  // temporary form
  std::ostringstream o2;
  std::osyncstream(o2) << "tmp" << 7 << '\n';
  std::cout << "tmp=[" << o2.str() << "]\n";
  // nested osyncstream over get_wrapped
  std::ostringstream o3;
  {
    std::osyncstream b1(o3);
    b1 << "Hello, ";
    {
      std::osyncstream(b1.get_wrapped()) << "Goodbye, " << "Planet!" << '\n';
    }
    b1 << "World!" << '\n';
  }
  std::cout << "nested=[" << o3.str() << "]\n";
}
