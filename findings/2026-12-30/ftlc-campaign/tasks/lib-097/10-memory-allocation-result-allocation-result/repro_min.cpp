#include <memory>
int main(){ std::allocation_result<int*> r; r.ptr = nullptr; r.count = 0; return r.count; }
