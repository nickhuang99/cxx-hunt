struct A
{
  // if defined inline here, no issue.
#ifdef A_CTOR_INLINE
  explicit consteval A(){}
#else
  explicit consteval A();
#endif
};

#ifndef A_CTOR_INLINE

consteval A::A()
{
}

#endif

struct M
{
#ifdef M_CTOR_CONSTEXPR
  constexpr M(int){}
#else
  M(int){}
#endif
  // if M ctor is constexpr, no issue.
};

template <typename T>
struct TS
{
  constexpr TS(const A& a):
    m(10) {}

  static const inline TS null{A{}};

  M m;
};

int main(){
  auto& r = TS<int>::null;
  return 0;
}
