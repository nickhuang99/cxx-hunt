S2(const S2 &) = delete;
S2(const S1 &);
S2(S1 &&);
template <typename...T> S2(T &&...);