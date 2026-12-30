c++: Add tests for C++29 P3847R1 - Lexical order for lambdas [PR125832]

I believe we already implement the P3847R1 - Lexical order for lambdas
paper, after all it is part of the ABI.
So, this patch just adds tests to verify that, so that we can mark this
as implemented (I'd say just Yes, even GCC 4.6 passes the second test
with -std=c++0x and GCC 4.8 with -std=c++1y the first test).

2026-06-25  Jakub Jelinek  <jakub@redhat.com>

        PR c++/125832
        * g++.dg/cpp29/lambda-order1.C: New test.
        * g++.dg/cpp29/lambda-order2.C: New test.

Reviewed-by: Jason Merrill <jason@redhat.com>