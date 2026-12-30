// 10-unique_ptr_operator_ltlt — operator<<(std::unique_ptr)  (P0758R1 / [util.smartptr.unique.ostream])
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <sstream>
#include <cstdio>
int main() {
    std::unique_ptr<int> p(new int(3));
    std::unique_ptr<int> z;
    std::ostringstream os;
    os << p << ' ' << z;
    std::string s = os.str();
    std::printf("nonnull_len=%d null_len=%d same_as_ptr=%d\n", (int)(s.find("0x") == 0), (int)(s.find("0x") != 0 && s.find("3") == std::string::npos), (int)(s.size() > 4));
    std::printf("null_is=%d\n", (int)(s.find("0x") != std::string::npos));
    std::printf("size_ge=%d\n", (int)(s.size() >= 3));
}
