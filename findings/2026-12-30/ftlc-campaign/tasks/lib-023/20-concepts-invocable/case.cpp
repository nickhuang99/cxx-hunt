#include <concepts>
#include <cstdio>
#include <functional>
struct F1 { void operator()(int) const {} };
struct F2 { void operator()() const {} };
struct F3 { int operator()(int, double) const { return 0; } };
struct NotCallable {};
struct RetVoid { void operator()(int) const {} };
struct RetInt { int operator()(int) const { return 0; } };
int freefn(int x) { return x; }
int main(){
  void (*fp)(int) = [](int){}; std::function<void(int)> std(nullptr); (void)std;
  std::printf("inv=%d %d %d\n", (int)std::invocable<F1, int>, (int)std::invocable<F2, int>, (int)std::invocable<NotCallable, int>);
  std::printf("inv_fn=%d %d\n", (int)std::invocable<decltype(&freefn), int>, (int)std::invocable<int(*(int)), int>);
  std::printf("nothrow=%d\n", (int)std::is_nothrow_invocable_v<F1, int>);
  std::printf("nothrow_r=%d\n", (int)std::is_nothrow_invocable_r_v<void, F1, int>);
  std::printf("inv_fp=%d\n", (int)std::invocable<decltype(fp), int>);
  std::printf("ordinary=%d\n", (int)std::invocable<F3, int, double>);
  auto lam = [](int x){ return x*2; };
  std::printf("lam=%d %d\n", (int)std::invocable<decltype(lam), int>, (int)std::invocable<decltype(lam), int, int>);
}
