int g = 0;
int g1 = 0;
template <auto *a>
struct A {
  void f() { g++; }
};

template < const auto * a>
struct A<a>{
  void f(){ g1++; }
};

int x = 0;
const int x1 = 0;
int main()
{
        {
          int t = 0;
          A<&x> a;
          t++;
          a.f();
          if (g != t)
            return 1;
        }
        int t = 0;
        if (0){
          A<(const int *)&x> a1;
          a1.f();
          t++;
          if (g1 != t)
            return 1;
        }
        {
          A<&x1> a1;
          a1.f();
          t++;
          if (g1 != t)
            return 1;
        }
        return 0;
}
