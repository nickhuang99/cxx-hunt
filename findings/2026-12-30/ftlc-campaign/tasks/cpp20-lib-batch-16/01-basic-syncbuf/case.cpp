#include <syncstream>
#include <sstream>
#include <iostream>
#include <string>
int main(){
  std::stringbuf sb;
  {
    std::syncbuf buf(&sb);
    buf.sputn("abc", 3);
    std::cout << "before_emit=[" << sb.str() << "]\n";
    bool ok = buf.emit();
    std::cout << "emit_ok=" << ok << " after=[" << sb.str() << "]\n";
    // emit on empty is true
    std::cout << "emit_again=" << buf.emit() << "\n";
    // put via overflow path (single char)
    buf.sputc('Z');
    std::cout << "mid=[" << sb.str() << "]\n";
  }
  std::cout << "after_dtor=[" << sb.str() << "]\n";
  // default ctor wrapped == nullptr
  std::syncbuf d;
  std::cout << "default_wrapped_null=" << (d.get_wrapped()==nullptr) << " emit_null=" << d.emit() << "\n";
  // set_emit_on_sync through sync
  std::stringbuf s2;
  std::syncbuf e(&s2);
  e.set_emit_on_sync(true);
  e.sputn("xyz",3);
  e.pubsync();
  std::cout << "after_sync=[" << s2.str() << "]\n";
  std::cout << "get_allocator_ok=" << (e.get_allocator() == std::allocator<char>()) << "\n";
  std::cout << "sb_ok=" << (dynamic_cast<std::streambuf*>(&e) != nullptr) << "\n";
}
