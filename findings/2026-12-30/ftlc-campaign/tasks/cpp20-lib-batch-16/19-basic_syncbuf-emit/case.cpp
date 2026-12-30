#include <syncstream>
#include <iostream>
#include <string>
struct FailBuf : std::streambuf {
  std::string got; int synced=0; bool fail_write=false;
  std::streamsize xsputn(const char* s, std::streamsize n) override {
    if (fail_write) return 0;
    got.append(s,(size_t)n); return n;
  }
  int overflow(int c) override { if (c==EOF) return EOF; if(fail_write) return EOF; got.push_back((char)c); return c; }
  int sync() override { synced++; return 0; }
};
int main(){
  FailBuf fb;
  std::syncbuf sb(&fb);
  sb.sputn("hello",5);
  std::cout << "emit1=" << sb.emit() << " got=[" << fb.got << "]\n";
  fb.fail_write = true;
  sb.sputn("XY",2);
  std::cout << "emit2_on_fail=" << sb.emit() << " got=[" << fb.got << "]\n";
  // pubsync called only if sync() called since last emit
  fb.fail_write = false;
  sb.sputn("z",1);
  sb.emit();
  std::cout << "synced_after_plain_emit=" << fb.synced << "\n";
  sb.sputn("w",1);
  sb.pubsync();            // records flush, emit_on_sync false
  std::cout << "synced_after_sync=" << fb.synced << " got=[" << fb.got << "]\n";
  sb.emit();
  std::cout << "synced_after_flush_emit=" << fb.synced << " got=[" << fb.got << "]\n";
}
