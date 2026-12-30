STD = 'C++14'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("is-polymorphic", "is_polymorphic", "C++14", "is_polymorphic 多态类/非多态类",
"""// std::is_polymorphic (C++14) — %(P)stypes/is_polymorphic.html
#include <type_traits>
#include <cstdio>
struct P { virtual void f(); };
struct N { void f(); };
int main(){ printf("%d %d %d\\n", (int)std::is_polymorphic<P>::value, (int)std::is_polymorphic<N>::value, (int)std::is_polymorphic<int>::value); return 0; }"""),
("meta", "metaprogramming library", "C++14", "元编程库页：conditional/declval",
"""// Metaprogramming library (C++14) — %(P)stypes.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d\\n", (int)std::is_same<std::conditional<true, int, double>::type, int>::value); return 0; }"""),
("move-constructible", "MoveConstructible", "C++14", "MoveConstructible 具名要求：unique_ptr 满足",
"""// C++ named requirement: MoveConstructible (C++14) — %(P)snamed_req/MoveConstructible.html
#include <memory>
#include <cstdio>
#include <type_traits>
int main(){ std::unique_ptr<int> a(new int(3)); std::unique_ptr<int> b(std::move(a));
  printf("%d %d\\n", (int)(b != nullptr), (int)std::is_move_constructible<std::unique_ptr<int>>::value); return 0; }"""),
("move-assignable", "MoveAssignable", "C++14", "MoveAssignable：unique_ptr 移动赋值",
"""// C++ named requirement: MoveAssignable (C++14) — %(P)snamed_req/MoveAssignable.html
#include <memory>
#include <cstdio>
int main(){ std::unique_ptr<int> a(new int(3)), b; b = std::move(a);
  printf("%d %d\\n", (int)(b != nullptr), (int)(a == nullptr)); return 0; }"""),
("trivially-copyable", "TriviallyCopyable", "C++14", "TriviallyCopyable：memcpy 往返",
"""// C++ named requirement: TriviallyCopyable (C++14) — %(P)snamed_req/TriviallyCopyable.html
#include <type_traits>
#include <cstring>
#include <cstdio>
struct S { int x; double y; };
int main(){ S a{1, 2.5}, b{}; std::memcpy(&b, &a, sizeof a);
  printf("%d %d %.1f\\n", (int)std::is_trivially_copyable<S>::value, b.x, b.y); return 0; }"""),
("trivial-type", "TrivialType", "C++14", "TrivialType：is_trivial",
"""// C++ named requirement: TrivialType (C++14) — %(P)snamed_req/TrivialType.html
#include <type_traits>
#include <cstdio>
struct T { int x; };
struct U { U(){} int x; };
int main(){ printf("%d %d\\n", (int)std::is_trivial<T>::value, (int)std::is_trivial<U>::value); return 0; }"""),
("standard-layout", "StandardLayoutType", "C++14", "StandardLayoutType：is_standard_layout + offsetof",
"""// C++ named requirement: StandardLayoutType (C++14) — %(P)snamed_req/StandardLayoutType.html
#include <type_traits>
#include <cstddef>
#include <cstdio>
struct S { int a; char b; };
int main(){ printf("%d %zu\\n", (int)std::is_standard_layout<S>::value, offsetof(S, b)); return 0; }"""),
("value-swappable", "ValueSwappable", "C++14", "ValueSwappable 具名要求：iter_swap 可用",
"""// C++ named requirement: ValueSwappable (C++14) — %(P)snamed_req/ValueSwappable.html
#include <vector>
#include <iterator>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; std::iter_swap(v.begin(), v.begin()+1); printf("%d %d\\n", v[0], v[1]); return 0; }"""),
("nullable-pointer", "NullablePointer", "C++14", "NullablePointer 具名要求：unique_ptr 满足",
"""// C++ named requirement: NullablePointer (C++14) — %(P)snamed_req/NullablePointer.html
#include <memory>
#include <cstdio>
int main(){ std::unique_ptr<int> p; bool e = (p == nullptr); p.reset(new int(5));
  printf("%d %d\\n", (int)e, (int)(p != nullptr)); return 0; }"""),
("hash-req", "Hash", "C++14", "Hash 具名要求：std::hash<int> 满足",
"""// C++ named requirement: Hash (C++14) — %(P)snamed_req/Hash.html
#include <functional>
#include <cstdio>
int main(){ std::hash<int> h; printf("%d\\n", (int)(h(42) == std::hash<int>()(42))); return 0; }"""),
("unordered-assoc-container", "UnorderedAssociativeContainer", "C++14", "UnorderedAssociativeContainer：unordered_map 基本操作",
"""// C++ named requirement: UnorderedAssociativeContainer (C++14) — %(P)snamed_req/UnorderedAssociativeContainer.html
#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_map<int,int> m{{1,2},{3,4}}; m.erase(1); printf("%zu %d\\n", m.size(), m.at(3)); return 0; }"""),
("default-insertable", "DefaultInsertable", "C++14", "DefaultInsertable：vector::resize",
"""// C++ named requirement: DefaultInsertable (C++14) — %(P)snamed_req/DefaultInsertable.html
#include <vector>
#include <cstdio>
struct D { int v = 7; };
int main(){ std::vector<D> v; v.resize(2); printf("%zu %d\\n", v.size(), v[1].v); return 0; }"""),
("copy-insertable", "CopyInsertable", "C++14", "CopyInsertable：vector::push_back 拷贝构造",
"""// C++ named requirement: CopyInsertable (C++14) — %(P)snamed_req/CopyInsertable.html
#include <vector>
#include <cstdio>
struct C { int v; C(int x):v(x){} C(const C& o):v(o.v+1){} };
int main(){ std::vector<C> v; C c(1); v.push_back(c); printf("%d\\n", v[0].v); return 0; }"""),
("move-insertable", "MoveInsertable", "C++14", "MoveInsertable：vector 移动构造",
"""// C++ named requirement: MoveInsertable (C++14) — %(P)snamed_req/MoveInsertable.html
#include <vector>
#include <memory>
#include <cstdio>
int main(){ std::vector<std::unique_ptr<int>> v; v.push_back(std::unique_ptr<int>(new int(3)));
  printf("%d\\n", *v[0]); return 0; }"""),
("emplace-constructible", "EmplaceConstructible", "C++14", "EmplaceConstructible：emplace_back 多参数",
"""// C++ named requirement: EmplaceConstructible (C++14) — %(P)snamed_req/EmplaceConstructible.html
#include <vector>
#include <cstdio>
struct E { int a, b; E(int x, int y):a(x),b(y){} };
int main(){ std::vector<E> v; v.emplace_back(2, 3); printf("%d %d\\n", v[0].a, v[0].b); return 0; }"""),
("erasable", "Erasable", "C++14", "Erasable：vector::erase",
"""// C++ named requirement: Erasable (C++14) — %(P)snamed_req/Erasable.html
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; v.erase(v.begin()+1); printf("%zu %d\\n", v.size(), v[1]); return 0; }"""),
("seed-sequence", "SeedSequence", "C++14", "SeedSequence 具名要求：mt19937 接受 seed_seq",
"""// C++ named requirement: SeedSequence (C++14) — %(P)snamed_req/SeedSequence.html
#include <random>
#include <cstdio>
int main(){ std::seed_seq s{1, 2, 3, 4}; std::mt19937 g(s); printf("%d\\n", (int)(g() == g())); return 0; }"""),
("random-number-engine", "RandomNumberEngine", "C++14", "RandomNumberEngine 具名要求：min/max/seed",
"""// C++ named requirement: RandomNumberEngine (C++14) — %(P)snamed_req/RandomNumberEngine.html
#include <random>
#include <cstdio>
int main(){ std::mt19937 g; g.seed(7); unsigned a = g(); g.seed(7); unsigned b = g();
  printf("%d %d\\n", (int)(a == b), (int)(std::mt19937::min() < std::mt19937::max())); return 0; }"""),
("random-number-distribution", "RandomNumberDistribution", "C++14", "RandomNumberDistribution：uniform_int_distribution",
"""// C++ named requirement: RandomNumberDistribution (C++14) — %(P)snamed_req/RandomNumberDistribution.html
#include <random>
#include <cstdio>
int main(){ std::uniform_int_distribution<int> d(1, 6); std::mt19937 g(1); int x = d(g);
  printf("%d %d\\n", (int)(x >= 1 && x <= 6), (int)(d.min() == 1 && d.max() == 6)); return 0; }"""),
("uniform-random-bit-generator", "UniformRandomBitGenerator", "C++14", "UniformRandomBitGenerator：mt19937 满足 min/max/result_type",
"""// C++ named requirement: UniformRandomBitGenerator (C++14) — %(P)snamed_req/UniformRandomBitGenerator.html
#include <random>
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d\\n", (int)std::mt19937::min(), (int)std::mt19937::max() == 4294967295U ? 1 : (int)std::mt19937::max()); return 0; }"""),
]
