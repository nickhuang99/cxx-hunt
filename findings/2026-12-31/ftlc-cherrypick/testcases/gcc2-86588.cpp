assert("foo" == std::string(v1));
assert(ranges::BidirectionalRange<decltype(v1)>());
assert(ranges::View<decltype(v1)>());