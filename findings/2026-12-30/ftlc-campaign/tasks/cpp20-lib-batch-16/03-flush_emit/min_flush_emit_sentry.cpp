#include <syncstream>
#include <sstream>
#include <ostream>
#include <iostream>
int main(){
  std::ostringstream out;
  std::osyncstream os(out);
  os << "abc";
  os.setstate(std::ios_base::badbit);   // stream is no longer good
  os << std::flush_emit;                // ISO [ostream.manip]/12: sentry fails -> buf->emit() NOT called
  std::cout << "out=[" << out.str() << "] rdstate=" << os.rdstate() << "\n";
}
