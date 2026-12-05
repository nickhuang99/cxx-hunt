// 决定性检验：const decltype(+lambda) 的 const 是否被丢弃？
template<class T> struct IsConst { static constexpr bool v = false; };
template<class T> struct IsConst<const T> { static constexpr bool v = true; };

template<class T,class U> struct Same { static constexpr bool v=false; };
template<class T> struct Same<T,T> { static constexpr bool v=true; };

using L = decltype(+[]{});           // void (*)()
typedef void (*Fn)();                // 同一类型，显式写法

// const 叠加是否一致
static_assert(Same<const L, const Fn>::v, "const L 应等于 const Fn");

// 关键：const L 是否仍是 const 类型
static_assert(IsConst<const L>::v, "const L 必须是 const 类型");
static_assert(IsConst<const Fn>::v, "const Fn 必须是 const 类型");
int main(){}
