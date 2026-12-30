#include <memory>
struct MyAlloc { using value_type = int; };
template<> struct std::allocator_traits<MyAlloc> { using value_type = int; }; // P2652R2: explicit specialization is ill-formed, no diagnostic required
int main(){ return 0; }
