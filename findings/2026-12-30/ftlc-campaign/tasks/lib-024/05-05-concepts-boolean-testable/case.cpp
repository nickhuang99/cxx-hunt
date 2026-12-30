#include <concepts>
#include <cstdio>
struct Good { operator bool() const { return true; } };
struct ExplicitB { explicit operator bool() const { return true; } };
struct NB {};
struct BadNot { operator bool() const { return true; } NB operator!() const { return {}; } };
struct FGood { Good operator()(int) const { return {}; } };
struct FExplicit { ExplicitB operator()(int) const { return {}; } };
struct FBadNot { BadNot operator()(int) const { return {}; } };
int main(){
  printf("%d %d %d\n", (int)std::predicate<FGood, int>, (int)std::predicate<FExplicit, int>,
         (int)std::predicate<FBadNot, int>);
}
