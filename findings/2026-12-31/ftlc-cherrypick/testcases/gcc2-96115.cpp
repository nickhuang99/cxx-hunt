int (*f)(SL) = &foo;
foo("asd"); // works fine
f("asd"); // error could not convert '(const char*) to SL