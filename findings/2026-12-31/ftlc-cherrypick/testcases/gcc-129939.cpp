
struct [[clang::trivial_abi]] Self {
  Self *self;
  constexpr Self () : self (this) {}
  constexpr Self (Self &&o) : self (o.self == &o ? this : o.self) {}
  constexpr ~Self () {}
};

struct Guard {
  constexpr ~Guard () noexcept (false) {}
};

constexpr Self make ()
{
  Guard g;
  return Self ();
}

static_assert ([] { Self s = make (); return s.self == &s; } ());
