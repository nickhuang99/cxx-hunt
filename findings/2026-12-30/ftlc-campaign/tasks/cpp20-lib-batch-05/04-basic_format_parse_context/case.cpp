// basic_format_parse_context<CharT> / format_parse_context / wformat_parse_context (C++20)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic_format_parse_context.html
// Why: formatter::parse gets the range of the format-spec plus argument-index bookkeeping.
#include <format>
#include <string_view>
#include <cstdio>
#include <cstring>

int main() {
  std::string_view sv = "abc{}";
  std::format_parse_context pc(sv, 2);
  printf("begin=%c len=%zu\n", *pc.begin(), (size_t)(pc.end() - pc.begin()));
  long id = pc.next_arg_id(), id2 = pc.next_arg_id();
  pc.advance_to(pc.begin() + 1);
  printf("ids=%ld,%ld adv=%c\n", id, id2, *pc.begin());
  const char* p = "xyz";
  std::format_parse_context pc2(p, 1);
  printf("ptr_len=%zu\n", (size_t)(pc2.end() - pc2.begin()));
  // mixing automatic and manual indexing in one context must throw format_error
  std::string_view s2 = "q";
  std::format_parse_context pc3(s2, 2);
  pc3.check_arg_id(1);
  bool threw = false;
  try { (void)pc3.next_arg_id(); } catch (const std::format_error&) { threw = true; }
  printf("mixed_threw=%d\n", (int)threw);
  // wformat_parse_context is the wchar_t alias
  printf("wsize=%d\n", (int)(sizeof(std::wformat_parse_context) == sizeof(std::format_parse_context)));
  return 0;
}
