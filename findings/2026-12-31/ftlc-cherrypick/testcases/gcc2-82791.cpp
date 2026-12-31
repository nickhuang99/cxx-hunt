auto foo = typeid(obj.*mfp).name(); //returns "void ()"
auto bar = (void(*)(void)) (obj.*mfp); //cast succeeds
auto baz = sizeof(obj.*mfp); //returns 1