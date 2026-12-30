#include <locale>
#include <string>
#include <cstdio>
// P2872R3: removing std::wstring_convert — positive case: <locale> facets / <codecvt> remain usable without it
int main() {
  std::ctype<wchar_t> const& ct = std::use_facet<std::ctype<wchar_t>>(std::locale::classic());
  std::wstring ws = L"hi!";
  ct.toupper(ws.data(), ws.data() + ws.size());
  printf("%ls %d\n", ws.c_str(), (int)ws.size());
  return 0;
}
