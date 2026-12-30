#include <type_traits>

struct Base {
  int reg;
};

struct Derived : Base {
  // BUG: implicit `this->reg` and `Base::reg` drop volatile; stores 1 and 3 eliminated at -O2
  void write_this() volatile {
    reg = 1;
    reg = 2;
    Base::reg = 3;
    Base::reg = 4;
  }
};

// Clang's own type system agrees these expressions have type `volatile int &`:
void check_types(volatile Derived &r, volatile Derived *d) {
  static_assert(std::is_same_v<decltype((r.reg)), volatile int &>);
  static_assert(std::is_same_v<decltype(((*d).reg)), volatile int &>);
  static_assert(std::is_same_v<decltype((d->reg)), volatile int &>);
  static_assert(std::is_same_v<decltype((r.Base::reg)), volatile int &>);
  static_assert(std::is_same_v<decltype((d->Base::reg)), volatile int &>);
}

// OK (fixed in #127824)
void write_ref(volatile Derived &d)      { d.reg = 1;        d.reg = 2;        }
void write_deref(volatile Derived *d)    { (*d).reg = 1;     (*d).reg = 2;     }

// BUG: emit non-volatile `store i32`; first write is eliminated at -O2
void write_ptr(volatile Derived *d)      { d->reg = 1;       d->reg = 2;       }
void write_ref_qual(volatile Derived &d) { d.Base::reg = 1;  d.Base::reg = 2;  }
void write_ptr_qual(volatile Derived *d) { d->Base::reg = 1; d->Base::reg = 2; }
