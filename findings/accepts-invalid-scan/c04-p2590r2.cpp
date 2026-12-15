// P2590R2 explicit lifetime management std::start_lifetime_as ; clang official: No
#include <memory>
int main(){ alignas(int) unsigned char buf[sizeof(int)]{}; int* p = std::start_lifetime_as<int>(buf); (void)p; }
