#include <memory>
constexpr int f(){ int* p = new int(1); return *p; }  // leak in constexpr is allowed in C++20? delete missing -> constexpr new must be deleted
int main(){ return f(); }
