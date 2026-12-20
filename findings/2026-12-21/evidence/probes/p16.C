// std::format availability guard
#if __has_include(<format>)
#include <format>
int main(){ auto s = std::format("{}", 42); return s.size()==2; }
#else
int main(){ return 0; }
#endif
