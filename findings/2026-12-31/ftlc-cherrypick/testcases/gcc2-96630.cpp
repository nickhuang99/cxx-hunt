int v;
constexpr const int& get() const { return v;}
constexpr ii& inc() { ++v; return *this;}