int(*f)(int) = [](auto t) -> decltype([=] { return t; } ()) { return t; };
