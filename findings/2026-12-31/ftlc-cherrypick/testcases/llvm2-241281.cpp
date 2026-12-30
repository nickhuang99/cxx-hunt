// V has two virtual functions f() & and f() &&. In D, X overrides f() & and
// Y overrides f() &&, so the call std::move(*v).f() must run Y::f() && with
// this == the Y subobject of g (not the X subobject).  Correct output: 0
// (clang gives f() & and f() && one shared vcall offset, so the thunk passes X.)
extern "C" int printf(const char *, ...);
struct V { virtual int f() & { return 1; } virtual int f() && { return 2; } };
struct Z { virtual void z() {} };
struct X : virtual V { int f() & override { return 3; } };
struct alignas(16) Y : virtual V { int f() && override; };
struct D : Z, X, Y {};   // Z at 0, X at 8, Y at 16
D g;
int Y::f() && { return (void *)this == (void *)static_cast<X *>(&g); }
int main() {
  V *v = &g;
  printf("%d\n", static_cast<V &&>(*v).f());
}
