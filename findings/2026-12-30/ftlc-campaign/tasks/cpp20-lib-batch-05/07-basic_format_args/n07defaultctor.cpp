// ill-formed probe: [format.args] gives basic_format_args only the
// format-arg-store converting constructor — no default constructor.
#include <format>
#include <cstdio>
int main() { std::format_args a{}; printf("%d\n", (int)(bool)a.get(0)); return 0; }
