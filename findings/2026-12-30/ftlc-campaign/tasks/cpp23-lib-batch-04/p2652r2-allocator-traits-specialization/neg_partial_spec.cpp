#include <memory>
struct MyAlloc { using value_type = int; };
template<class T> struct std::allocator_traits<MyAlloc> { }; // also ill-formed (not deducible)
int main(){ return 0; }
