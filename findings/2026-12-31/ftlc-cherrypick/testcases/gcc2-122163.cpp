// not an ODR-use of 'r' so no capture needed.
auto a = [] { r = 2; };
auto b = [&] { r = 3; };