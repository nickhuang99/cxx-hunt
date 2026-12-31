#include <sstream>
#include <cstdio>
int main() {
    std::ostringstream s;
    s << "abc";
    std::ostream& r = s.flush();
    std::printf("same=%d str=%s\n", (int)(&r == &s), s.str().c_str());
    return 0;
}
