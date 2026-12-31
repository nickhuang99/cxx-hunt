<source>: In lambda function:
<source>:1:31: error: invalid use of 'auto'
    1 |     template<int = []{ return 0; }()>
      |                               ^
<source>:1:31: error: could not convert '0' from 'int' to 'auto'
<source>: At global scope:
<source>:1:20: error: use of '<lambda()>' before deduction of 'auto'
    1 |     template<int = []{ return 0; }()>
      |                    ^~~~~~~~~~~~~~~
<source>: In static member function 'static auto<lambda()>::_FUN()':
<source>:1:20: error: invalid use of 'auto'
<source>: At global scope:
<source>:1:36: internal compiler error: Segmentation fault
    1 |     template<int = []{ return 0; }()>
      |                                    ^