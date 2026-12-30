// negative probe: implicit conversion to a coarser integral duration is ill-formed
#include <chrono>
int main() { std::chrono::milliseconds ms(1); std::chrono::seconds s = ms; (void)s; return 0; }
