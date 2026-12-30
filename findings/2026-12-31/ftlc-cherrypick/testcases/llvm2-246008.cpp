template <class T, class U> concept same_as = __is_same(T, U);
template <class T> T &&declval();

template <class T>
concept has_int_x = same_as<decltype(declval<T>().x), int>;

class A { int x; };  // x is private

static_assert(!has_int_x<A>);  // clang >= 22: static assertion failed

// Fine on all versions: the same check written as an atomic constraint.
template <class T>
concept has_int_x_atomic = __is_same(decltype(declval<T>().x), int);
static_assert(!has_int_x_atomic<A>);
