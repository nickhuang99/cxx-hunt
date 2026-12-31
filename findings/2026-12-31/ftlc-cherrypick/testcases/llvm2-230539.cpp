template <class T> concept C = true;
template <typename T, C auto Default = [](int) { return T{}; }>
constexpr auto V = Default;
