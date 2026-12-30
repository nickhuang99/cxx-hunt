#include <string>
#include <string_view>
#include <cstdio>
// P2591R5: concatenation of strings and string views (mixed operands; sv+sv is NOT added)
int main() {
  std::string s = "ab"; const std::string_view sv = "cd";
  std::string r1 = s + sv;          // string + string_view
  std::string r2 = sv + s;          // string_view + string
  std::string r3 = s + sv + "ef";   // chained, string + string_view + const char*
  std::string r4 = std::string("x") + sv;
  printf("%s %s %s %s\n", r1.c_str(), r2.c_str(), r3.c_str(), r4.c_str());
  // boundary: wchar_t variant
  std::wstring ws = L"W"; const std::wstring_view wsv = L"V";
  std::wstring wr = ws + wsv;
  std::wstring wr2 = wsv + ws;
  printf("%d %d\n", (int)wr.size(), (int)wr2.size());
  return 0;
}
