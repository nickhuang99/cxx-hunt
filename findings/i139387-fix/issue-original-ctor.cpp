template<class> struct delegate;
template<class R, class... A> struct delegate<R(A...)> {
  R (*fn)(void*, A...);
  void* obj;
  template<class F> delegate(F f) : fn([](void* o, A... a){ return (*static_cast<F*>(o))(a...); }), obj(new F(f)) {}
  R operator()(A... a) const { return fn(obj, a...); }
};
class A0 {};
class A1 : public A0 {};
class B1 : public A1 {
public:
  B1(delegate<A0*(void*)> mem_alloc) : A1([mem_alloc](void **ptr, delegate<void(void*)> del) { *ptr = mem_alloc(del);}) {}
};
int main() {}
