          decltype([]<class T>(T) -> decltype([&]<class U>(U x)
                                                requires requires { x.a(); }
                                              {}(T())) {}),
                   int>);