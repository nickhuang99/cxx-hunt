// [util.smartptr.shared.cast] p5,6: behavior undefined unless const_cast<T*>((U*)nullptr)
// is well formed.  U=B (polymorphic base), T=D (derived): const_cast<D*>(B*) is
// ill-formed (gcc/clang reject), so const_pointer_cast<D>(shared_ptr<B>) must be
// rejected too.  ftlc accepts it.
#include <memory>
struct B { virtual ~B() {} };
struct D : B {};
int main(){
  auto b = std::make_shared<B>();
  auto d = std::const_pointer_cast<D>(b);
  return d ? 0 : 0;
}
