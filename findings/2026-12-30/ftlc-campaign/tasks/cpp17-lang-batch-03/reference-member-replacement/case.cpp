// P0137R1 Replacement of class objects containing reference members — C++17
// Reference: cppreference language/reference.html + language/lifetime.html (transparently replaceable);
//            ISO N4659 [basic.life] (P0137R1 removed the "no reference member" restriction)
// Why: allow an object that contains a reference member to be transparently replaced by placement new,
//      so the old name/pointer can be used to refer to the new object (and the reference is re-bound).
#include <iostream>
#include <new>

struct Ref {
  int& r;
  Ref(int& x) : r(x) {}
  int get() const { return r; }
};

int main() {
  int a = 1, b = 2;
  Ref obj(a);
  obj.r = 10;                          // writes a
  int before = obj.get();
  new (&obj) Ref(b);                   // replace object containing a reference member (C++17: OK)
  obj.r = 20;                          // writes b (reference re-bound by the new object)
  std::cout << before << ' ' << a << ' ' << b << ' ' << obj.get() << ' ' << (&obj.r == &b ? 1 : 0) << '\n';
  return 0;
}
