// gen: JSON schema -> C++ constexpr header. Data plugin reads schema.json at compile time.
#include <cstdio>
#include <string_view>
struct Limits { long max_body; long burst; };
struct Schema {
  std::string_view service;
  long port;
  long timeout_ms;
  std::string_view tags[2];
  Limits limits;
};
constexpr Schema schema = __load("schema.json");
int main(){
  std::printf("// generated from schema.json by gen (ftlc data plugin)\n#pragma once\n#include <string_view>\n\n");
  std::printf("inline constexpr std::string_view kService = \"%.*s\";\n", (int)schema.service.size(), schema.service.data());
  std::printf("inline constexpr long kPort = %ld;\n", schema.port);
  std::printf("inline constexpr long kTimeoutMs = %ld;\n", schema.timeout_ms);
  std::printf("inline constexpr long kMaxBody = %ld;\n", schema.limits.max_body);
  std::printf("inline constexpr long kBurst = %ld;\n", schema.limits.burst);
  std::printf("inline constexpr std::string_view kTags[] = {\n");
  for (auto& t : schema.tags) std::printf("  \"%.*s\",\n", (int)t.size(), t.data());
  std::printf("};\n");
  return 0;
}
