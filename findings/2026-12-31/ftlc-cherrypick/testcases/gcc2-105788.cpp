[&](auto r) { 
  if constexpr (std::ranges::range<decltype(r)>)
    return std::views::drop(args); })
| ...);