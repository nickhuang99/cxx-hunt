// protected basic_streambuf::setg / operator= must not be callable from outside
#include <sstream>
int main() {
    std::ostringstream s;
    s.rdbuf()->setg(0, 0, 0);   // must be rejected: setg is protected
    return 0;
}
