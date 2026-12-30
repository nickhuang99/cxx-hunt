template<typename>
using a = auto() -> void;

template<typename T>
struct s {
	a<T> f;
};
auto x = s<void>();
