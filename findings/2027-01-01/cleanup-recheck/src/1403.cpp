#include <array>
#include <memory>
int main(){ std::unique_ptr<int> a[2]; auto r = std::to_array(a); (void)r; return 0; }
