// P2166R1 negative probe: std::string(nullptr) / string_view(nullptr) must be compile-time errors
#include <string>
int main() { std::string s(nullptr); return (int)s.size(); }
