auto s = f(2);
const auto e = f(2);  // this line forces to call f() in compile time hence the error happens.
return s;