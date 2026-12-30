#include <syncstream>
#include <sstream>
#include <cstdio>
struct SB : std::basic_syncbuf<char> { using basic_syncbuf<char>::basic_syncbuf; int do_sync(){ return sync(); } };
int main(){ SB sb{static_cast<std::streambuf*>(nullptr)}; std::printf("rc=%d\n", sb.do_sync()); }
