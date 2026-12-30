// basic_format_arg<Context> (C++20, P0645R10)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic_format_arg.html
// Why: type-erased storage of one formatting argument, visited through visit_format_arg.
#include <format>
#include <string>
#include <cstdio>

int main() {
  std::basic_format_arg<std::format_context> empty;
  printf("empty_bool=%d\n", (int)(bool)empty);
  int mono = 0;
  std::visit_format_arg([&](auto&& v) {
    if constexpr (std::is_same_v<std::decay_t<decltype(v)>, std::monostate>) mono = 1;
  }, empty);
  printf("empty_mono=%d\n", mono);

  int i = -1; unsigned u = 2; long long ll = -3; unsigned long long ull = 4;
  float f = 1.f; double d = 2.; long double ld = 3.;
  bool b = true; char c = 'c'; const char* cs = "p"; std::string s = "s"; const void* vp = nullptr;
  auto st = std::make_format_args(i, u, ll, ull, f, d, ld, b, c, cs, s, vp);
  std::format_args a = st;
  for (size_t k = 0; k < 13; ++k) {
    const char* tag = "?";
    std::visit_format_arg([&](auto&& x) {
      using T = std::decay_t<decltype(x)>;
      if constexpr (std::is_same_v<T, bool>) tag = "bool";
      else if constexpr (std::is_same_v<T, char>) tag = "char";
      else if constexpr (std::is_same_v<T, int>) tag = "int";
      else if constexpr (std::is_same_v<T, unsigned>) tag = "uint";
      else if constexpr (std::is_same_v<T, long long>) tag = "ll";
      else if constexpr (std::is_same_v<T, unsigned long long>) tag = "ull";
      else if constexpr (std::is_same_v<T, float>) tag = "float";
      else if constexpr (std::is_same_v<T, double>) tag = "double";
      else if constexpr (std::is_same_v<T, long double>) tag = "ld";
      else if constexpr (std::is_same_v<T, const char*>) tag = "cstr";
      else if constexpr (std::is_same_v<T, std::string_view>) tag = "sv";
      else if constexpr (std::is_same_v<T, const void*>) tag = "vp";
      else if constexpr (std::is_same_v<T, std::monostate>) tag = "mono";
    }, a.get(k));
    printf("%s ", tag);
  }
  printf("\n");
  return 0;
}
