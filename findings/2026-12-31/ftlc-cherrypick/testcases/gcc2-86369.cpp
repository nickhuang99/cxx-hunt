constexpr auto p1 = "test3";
constexpr auto p2 = "test4";
constexpr auto b1 = (name3(p1) == name3(p1)); // should be true
constexpr auto b2 = (name3(p1) == name3(p2)); // should be false