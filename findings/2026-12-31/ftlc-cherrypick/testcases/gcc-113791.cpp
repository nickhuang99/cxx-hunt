static_assert(std::is_convertible_v<KeyP, Key>);
auto i = map.find(key);
return i != map.end() ? i->second : std::move(defval);