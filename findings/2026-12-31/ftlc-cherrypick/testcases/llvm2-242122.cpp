template <typename T> struct S {
  enum { id = _Generic(T(), void: 1) };
};

S<void()>::s;
