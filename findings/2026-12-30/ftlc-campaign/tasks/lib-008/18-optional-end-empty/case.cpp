#include <optional>
#include <cstdio>
int main(){ std::optional<int> b; printf("%d\n", (int)(b.begin() == b.end())); }
