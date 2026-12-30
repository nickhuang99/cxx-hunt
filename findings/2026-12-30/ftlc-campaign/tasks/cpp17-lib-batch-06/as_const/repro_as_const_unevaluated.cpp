// minimal repro (std::as_const 实例): as_const(const T&&) = delete
// decltype(std::as_const(0)) 该被拒绝；ftlc 接受。
#include <utility>
static_assert(sizeof(decltype(std::as_const(0))) == sizeof(int), "x");
int main() { return 0; }
