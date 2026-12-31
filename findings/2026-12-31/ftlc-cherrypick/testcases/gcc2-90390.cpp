int& iref2 = {s}; // clang++ error, g++ compiles fine:
                  // `s` is converted
                  // to a temporary int and binds with
                  // lvalue reference