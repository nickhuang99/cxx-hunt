#include <concepts>

struct X {
    operator bool() const = delete; 

   
    operator int() const {
        return 1;
    }
};

template<typename T>
concept shiftable = requires(T x) {
    1 << x;
};

static_assert(!std::convertible_to<X, bool>);
static_assert(!shiftable<X>); // fails with MSVC and gcc, compiles with clang
