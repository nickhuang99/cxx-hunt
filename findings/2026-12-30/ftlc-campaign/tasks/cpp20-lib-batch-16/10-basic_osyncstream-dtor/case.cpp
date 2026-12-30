#include <syncstream>
#include <sstream>
#include <iostream>
int main(){
  std::ostringstream out;
  std::osyncstream os(out);
  os << "chunk";
  // rdbuf returns pointer to the internal basic_syncbuf; same as streambuf base of stream
  auto* sb = os.rdbuf();
  std::cout << "rdbuf_nonnull=" << (sb!=nullptr) << " same_as_base=" << ((std::streambuf*)sb == os.basic_ostream<char>::rdbuf()) << "\n";
  std::cout << "get_wrapped_eq_outbuf=" << (os.get_wrapped()==out.rdbuf()) << "\n";
  std::cout << "rdbuf_wrapped_eq=" << (sb->get_wrapped()==out.rdbuf()) << "\n";
  // emit via rdbuf()->emit()
  std::cout << "sb_emit=" << sb->emit() << " out=[" << out.str() << "]\n";
  // emit again empty
  os.emit();
  std::cout << "good=" << os.good() << "\n";
  // destructor emits: buffered data without explicit emit
  std::ostringstream o2;
  { std::osyncstream t(o2); t << "dtor-emitted"; std::cout << "before_dtor=[" << o2.str() << "]\n"; }
  std::cout << "after_dtor=[" << o2.str() << "]\n";
  // move constructor: source get_wrapped()==nullptr
  std::ostringstream o3;
  std::osyncstream m1(o3);
  m1 << "mv";
  std::osyncstream m2(std::move(m1));
  std::cout << "m1.wrapped_null=" << (m1.get_wrapped()==nullptr) << " m2.w=" << (m2.get_wrapped()==o3.rdbuf()) << "\n";
  m2.emit();
  std::cout << "o3=[" << o3.str() << "]\n";
  // ctor from basic_ostream&
  std::osyncstream m3(o3);
  m3 << "from_ostream";
  m3.emit();
  std::cout << "o3b=[" << o3.str() << "]\n";
}
