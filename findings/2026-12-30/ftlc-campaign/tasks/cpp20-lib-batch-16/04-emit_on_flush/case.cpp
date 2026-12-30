#include <ostream>
#include <syncstream>
#include <sstream>
#include <iostream>
int main(){
  std::ostringstream out;
  {
    std::osyncstream os(out);
    os << "a";
    os << std::emit_on_flush;
    os << std::flush;           // should emit now
    std::cout << "after_flush1=[" << out.str() << "]\n";
    os << "b";
    os << std::noemit_on_flush;
    os << std::flush;           // should NOT emit
    std::cout << "after_flush2=[" << out.str() << "]\n";
    os << std::emit_on_flush << std::flush; // emit b
    std::cout << "after_flush3=[" << out.str() << "]\n";
  }
  std::cout << "end=[" << out.str() << "]\n";
  // no effect on a plain stream
  std::ostringstream p;
  p << std::emit_on_flush << "k" << std::noemit_on_flush;
  std::cout << "plain=[" << p.str() << "] good=" << p.good() << "\n";
}
