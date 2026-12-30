template <typename = void>
struct X {
    // clang: pass
    // gcc  : pass
    // msvc : pass
    // edg  : pass
    struct Y {
        static const int a = sizeof(X);
    };

    // clang: pass
    // gcc  : fail
    // msvc : fail
    // edg  : pass
    enum class Z {
        b = sizeof(X),
    };

    // clang: pass
    // gcc  : pass
    // msvc : fail
    // edg  : fail
    static inline int c = sizeof(X);

    // clang: pass
    // gcc  : pass
    // msvc : pass
    // edg  : pass
    template <typename = void>
    static const int d = sizeof(X);

    // clang: fail
    // gcc  : pass
    // msvc : fail
    // edg  : fail
    // static const int e = sizeof(X);
};

int a = X<>::Y::a;
auto b = X<>::Z::b;
int c = X<>::c;
int d = X<>::d<>;
// int e = X<>::e;
