// generated from schema.json by gen (ftlc data plugin)
#pragma once
#include <string_view>

inline constexpr std::string_view kService = "metrics-gw";
inline constexpr long kPort = 9100;
inline constexpr long kTimeoutMs = 1500;
inline constexpr long kMaxBody = 65536;
inline constexpr long kBurst = 3;
inline constexpr std::string_view kTags[] = {
  "edge",
  "prod",
};
