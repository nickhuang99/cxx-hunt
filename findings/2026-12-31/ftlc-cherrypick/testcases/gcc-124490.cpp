#if 1  // change to '0' to fix
#define TYPE auto
#else
#define TYPE decltype(^^::)
#endif

consteval void f() {
  template for (constexpr TYPE dm : {^^int}) {
    (void) [dm] {
      (void) dm;
    };
  }
}
