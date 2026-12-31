#include <optional>
#include <cstdio>
int main(){ std::optional<int> o(5); printf("%d\n", (int)(o.end() - o.begin())); }
