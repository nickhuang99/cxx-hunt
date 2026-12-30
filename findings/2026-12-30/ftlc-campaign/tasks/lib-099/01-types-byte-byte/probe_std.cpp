#include <cstddef>
int main(){ std::byte b{0x7f}; return (int)b == 0x7f ? 0 : 1; }
