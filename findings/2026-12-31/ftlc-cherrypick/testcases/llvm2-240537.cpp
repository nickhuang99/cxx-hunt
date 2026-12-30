__attribute__((section(".bss")))
[[maybe_unused]]  // OK
int x;

namespace {
__attribute__((section(".bss")))
[[maybe_unused]]  // error: an attribute list cannot appear here
int y;
}
