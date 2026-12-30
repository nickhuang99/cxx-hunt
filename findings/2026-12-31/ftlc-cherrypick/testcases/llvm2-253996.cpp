struct NC {
  int x;
  NC& operator=(NC&) = default; // Same behavior with `= delete`
};
static_assert(__is_trivially_copyable(NC), "");

struct D {
  NC first;
  D(const D&) = default;
  D(D&&) = default;
  D& operator=(const D&) = delete;
};
static_assert(__is_trivially_copyable(D), "");
