// edge probe: invoke_result on member pointers, void returns, SFINAE friendliness
#include <type_traits>
#include <cstdio>
struct Obj { int mem; int f(int) const { return mem; } };
static_assert(std::is_same<std::invoke_result<int (Obj::*)(int) const, const Obj&, int>::type, int>::value, "mp");
static_assert(std::is_invocable<decltype(&Obj::mem), Obj&>::value, "data member");
static_assert(!std::is_invocable<int>::value, "int not invocable");
struct V { void operator()() const {} };
static_assert(std::is_invocable<V>::value && std::is_invocable_r<void, V>::value, "void");
static_assert(!std::is_invocable_r<int, V>::value, "void cannot convert to int");
static_assert(std::is_same<std::invoke_result_t<V>, void>::value, "invoke_result_t");
int main(){ Obj o{3}; auto m = &Obj::f; std::printf("m=%d\n", (o.*m)(5)); return 0; }
