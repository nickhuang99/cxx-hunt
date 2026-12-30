#include <memory>
int main(){ int x=1; std::declare_reachable(&x); return 0; }
