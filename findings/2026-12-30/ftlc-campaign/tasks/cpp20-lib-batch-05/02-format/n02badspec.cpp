// negative probe: a non-valid format-spec for the argument type must be rejected at compile time
#include <format>
#include <cstdio>
int main() { printf("%s\n", std::format("{:s}", 1).c_str()); }
