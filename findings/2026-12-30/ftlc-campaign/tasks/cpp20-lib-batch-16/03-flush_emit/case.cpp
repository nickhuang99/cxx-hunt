#include <ostream>
#include <syncstream>
#include <sstream>
#include <iostream>
int main(){
  std::ostringstream out;
  {
    std::osyncstream os(out);
    os << "part1";
    os << std::flush_emit;
    std::cout << "after_flush_emit=[" << out.str() << "]\n";
    os << "part2";
  }
  std::cout << "end=[" << out.str() << "]\n";
  // flush_emit on non-syncbuf stream: no effect, returns os, stream still good
  std::ostringstream plain;
  plain << "x" << std::flush_emit << "y";
  std::cout << "plain=[" << plain.str() << "] good=" << plain.good() << "\n";
  // flush_emit on a syncbuf whose wrapped is null -> badbit? (ISO: rdbuf is basic_syncbuf* -> emit false -> badbit)
  std::syncbuf nb; // wrapped null; wrap in ostream
  std::ostream os2(&nb);
  os2 << "q" << std::flush_emit;
  std::cout << "nullbuf_bad=" << (os2.rdstate() & std::ios_base::badbit) << "\n";
}
