c++: Handle bit-fields in COND_EXPR during constant evaluation [PR128633]

The following testcase is miscompiled, because COND_EXPR still has
unpromoted bit-field operands (more so since my change not to do
constant evaluation on cp_fold processed bodies) and we don't actually
promote them when they are prvalues.

2026-12-12  Jakub Jelinek  <jakub@redhat.com>

        PR c++/128633
        * constexpr.cc (cxx_eval_conditional_expression): For COND_EXPR if
        lval is vc_prvalue and val is bit-field, convert it to COND_EXPR type.

        * g++.dg/cpp0x/constexpr-128633.C: New test.

Reviewed-by: Jason Merrill <jason@redhat.com>