// N2442 Unicode string literals — case.cpp (-std=c++11 -O0)
#include <cstdio>
#include <cstring>
#include <cwchar>

int main() {
  const char u8s[] = u8"h\u00e9llo";          // UTF-8, u8"" produces const char[]
  const char16_t u16s[] = u"CJK \u4e2d";      // UTF-16
  const char32_t u32s[] = U"smile \U0001F600"; // UTF-32
  const wchar_t ws[] = L"wide \u00e9";         // wide

  printf("u8=%s len=%zu size=%zu\n", u8s, strlen(u8s), sizeof(u8s));
  printf("u16_len=%zu u16_bytes=", sizeof(u16s) / sizeof(u16s[0]));
  for (size_t i = 0; i < sizeof(u16s) / sizeof(u16s[0]); ++i) printf(" %04x", (unsigned)u16s[i]);
  printf("\n");
  printf("u32_len=%zu u32:", sizeof(u32s) / sizeof(u32s[0]));
  for (size_t i = 0; i < sizeof(u32s) / sizeof(u32s[0]); ++i) printf(" %08x", (unsigned)u32s[i]);
  printf("\n");
  printf("wlen=%zu wbytes=", sizeof(ws) / sizeof(ws[0]));
  for (size_t i = 0; i < sizeof(ws) / sizeof(ws[0]); ++i) printf(" %x", (unsigned)ws[i]);
  printf("\n");
  printf("types=%d,%d,%d,%d\n",
         (int)sizeof(char16_t), (int)sizeof(char32_t), (int)sizeof(u"A"[0]), (int)sizeof(U"A"[0]));
  return 0;
}
