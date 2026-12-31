typedef void(*arr[T::value])();
new arr;                     // OK
new (void(*[(T::value)])()); // OK
new (void(*[T::value])());   // error: capture of non-variable 'T'