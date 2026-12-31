$ g++ --version
gcc version 16.2.0 (GCC)
$ g++ -std=c++20 -fsyntax-only repro.C
repro.C:20:6: error: no declaration matches 'void A<T>::g()' [-Wtemplate-body]
   20 | void A<B>::g(C)
      |      ^~~~
  * there is 1 candidate
    * candidate is: 'template<class T> template<class U> void A<T>::g(U)'
(exit 1)