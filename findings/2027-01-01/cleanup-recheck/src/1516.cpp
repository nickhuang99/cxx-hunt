#include <sstream>
int main() {
    std::ostringstream s;
    s.rdbuf()->setg(0, 0, 0);   // setg is a PROTECTED member of std::basic_streambuf
    return 0;
}
