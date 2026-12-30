#include <memory>
int main(){ int x=1; std::declare_no_pointers((char*)&x,4); return 0; }
