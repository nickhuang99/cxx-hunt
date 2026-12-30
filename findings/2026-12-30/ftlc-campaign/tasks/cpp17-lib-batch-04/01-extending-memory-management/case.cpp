// P0040R3 Extending memory management tools: destroy_at/destroy/destroy_n,
// uninitialized_move/n, uninitialized_default_construct/n, uninitialized_value_construct/n
#include <memory>
#include <new>
#include <cstdio>
#include <string>
static int ctor=0, dtor=0;
struct T {
  std::string s;
  int v;
  T() : s("default"), v(7) { ++ctor; }
  explicit T(int x) : s("v"), v(x) { ++ctor; }
  T(T&& o) noexcept : s(std::move(o.s)), v(o.v) { ++ctor; }
  T& operator=(T&& o) noexcept { s=std::move(o.s); v=o.v; return *this; }
  ~T() { ++dtor; }
};
int main(){
  alignas(T) unsigned char storage[4*sizeof(T)];
  T* p = reinterpret_cast<T*>(storage);
  // uninitialized_default_construct_n: default-initialization
  T* e = std::uninitialized_default_construct_n(p, 2);
  std::printf("def %d %d %d %d\n", (int)(e-p), ctor, dtor, p[1].v);
  // uninitialized_value_construct_n on a fresh buffer
  {
    alignas(T) unsigned char s2[2*sizeof(T)];
    T* q = reinterpret_cast<T*>(s2);
    T* qe = std::uninitialized_value_construct_n(q, 2);
    std::printf("val %d %d\n", (int)(qe-q), q[0].v);
    std::destroy(q, qe);
  }
  std::printf("after_destroy_range dtor=%d\n", dtor);
  // uninitialized_move_n into fresh storage
  {
    alignas(T) unsigned char s3[2*sizeof(T)];
    T* r = reinterpret_cast<T*>(s3);
    p[0].v = 42;
    auto re = std::uninitialized_move_n(p, 2, r);
    std::printf("move %d %d %d\n", re.first == r + 2, r[0].v, r[1].v);
    std::destroy_at(r); std::destroy_at(r+1);
  }
  // single destroy_at + destroy_n on the original
  std::destroy_at(p);
  std::destroy_n(p+1, 1);
  std::printf("final ctor=%d dtor=%d\n", ctor, dtor);
  return 0;
}
