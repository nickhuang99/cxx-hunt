#include <concepts>
#include <cstdio>
#include <type_traits>
#include <functional>
struct Init { int v; };
struct NoDefault { NoDefault() = delete; int v; };
struct MoveOnly { MoveOnly()=default; MoveOnly(MoveOnly&&)=default; MoveOnly& operator=(MoveOnly&&)=default; MoveOnly(const MoveOnly&)=delete; };
struct Eq { int v; bool operator==(const Eq& o) const { return v==o.v; } };
template<class T> concept Add = requires(T a, T b){ a + b; };
struct HasAdd { int operator+(int) const { return 1; } };
struct F2 { int operator()(int a, int b) const { return a + b; } };
struct Pred { bool operator()(int x) const { return x > 0; } };
int main(){
  std::printf("same=%d %d %d\n", std::same_as<int,int>, std::same_as<int,long>, std::same_as<const int&, const int&>);
  std::printf("derived=%d %d\n", std::derived_from<Eq, Eq>, std::derived_from<int, Eq>);
  std::printf("conv=%d %d\n", std::convertible_to<int, double>, std::convertible_to<double, int>);
  std::printf("common=%d\n", (int)std::same_as<std::common_reference_t<int&, const int&>, const int&>);
  std::printf("integ=%d %d %d\n", std::integral<int>, std::integral<bool>, std::integral<float>);
  std::printf("signed=%d %d\n", std::signed_integral<int>, std::signed_integral<unsigned>);
  std::printf("unsign=%d %d\n", std::unsigned_integral<unsigned>, std::unsigned_integral<int>);
  std::printf("fp=%d %d\n", (int)std::floating_point<double>, (int)std::floating_point<float>);
  std::printf("assign=%d %d\n", std::assignable_from<int&, int>, std::assignable_from<const int&, int>);
  std::printf("swappable=%d\n", std::swappable<Eq>);
  std::printf("destruct=%d\n", std::destructible<Eq>);
  std::printf("cf=%d %d\n", std::constructible_from<Init, int>, std::constructible_from<NoDefault>);
  std::printf("definit=%d %d\n", std::default_initializable<Init>, std::default_initializable<NoDefault>);
  std::printf("mov=%d %d\n", std::move_constructible<MoveOnly>, std::move_constructible<NoDefault>);
  std::printf("copy=%d %d\n", std::copy_constructible<Eq>, std::copy_constructible<MoveOnly>);
  std::printf("eqcomp=%d %d\n", std::equality_comparable<Eq>, std::equality_comparable<HasAdd>);
  std::printf("totord=%d %d\n", std::totally_ordered<int>, std::totally_ordered<Eq>);
  std::printf("movable=%d %d\n", (int)std::movable<MoveOnly>, (int)std::movable<NoDefault>);
  std::printf("copyable=%d\n", std::copyable<Eq>);
  std::printf("semireg=%d %d\n", std::semiregular<Eq>, std::semiregular<MoveOnly>);
  std::printf("regular=%d\n", std::regular<Eq>);
  std::printf("invocable=%d %d\n", (int)std::invocable<F2, int, int>, (int)std::invocable<F2, int>);
  std::printf("predicate=%d\n", (int)std::predicate<Pred, int>);
  std::printf("relation=%d\n", (int)std::relation<std::less<>, int, int>);
}
