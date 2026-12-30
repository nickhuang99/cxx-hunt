c++: Add tests for C++29 P3899R3 - Clarify the behavior of floating-point overflow [PR125824]

As the P3899R3 paper says, it standardizes the GCC 15 behavior.

The following patch adds tests from the paper.
On the second test it seems to report the expected diagnostics
starting with PR104389 fix, so I think in cxx-status.html we should
say it is supported since GCC 12.  The first test obviously needs
at least GCC 13 because it uses the extended floating point types.

2026-06-25  Jakub Jelinek  <jakub@redhat.com>

        PR c++/125824
        * lib/target-supports.exp
        (check_effective_target_flt_dbl_ldbl_inf_nan): New.
        * g++.dg/cpp29/ext-floating1.C: New test.
        * g++.dg/cpp29/std-floating1.C: New test.

Reviewed-by: Jason Merrill <jason@redhat.com>