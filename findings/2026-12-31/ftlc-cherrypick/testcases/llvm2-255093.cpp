template <class... Ts>
constexpr auto nested(Ts... xs) {
  return [...captured = xs]<class... Us>(Us... ys) {
    return [...inner = ys]<class... Vs>(Vs... zs) {
      return (captured + ... + 0) + (inner + ... + 0) + (zs + ... + 0);
    };
  };
}

int main() {
  return nested(1)(2)(3);
}
