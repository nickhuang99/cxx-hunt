// N2442 Raw string literals — case.cpp (-std=c++11 -O0)
#include <cstdio>
#include <cstring>

int main() {
  const char* r1 = R"(a\nb\t"quoted"\\)";      // no escape processing
  const char* r2 = R"delim(line with )" inside)delim";
  const char* r3 = R"(first
second
third)";
  const char* r4 = R"x(
)x";
  const char* r5 = R"()";                    // empty raw string
  const char* r6 = "utf8 \u00e9 raw-escaped";
  printf("r1=[%s] len=%zu\n", r1, strlen(r1));
  printf("r2=[%s] len=%zu\n", r2, strlen(r2));
  printf("r3=[%s] len=%zu nl=%d\n", r3, strlen(r3), (int)(strchr(r3, '\n') != 0));
  printf("r4=[%s] len=%zu\n", r4, strlen(r4));
  printf("r5_len=%zu r6=[%s] len=%zu\n", strlen(r5), r6, strlen(r6));
  const char* joined = "abc" R"(def)" "ghi";
  printf("joined=[%s] len=%zu\n", joined, strlen(joined));
  return 0;
}
