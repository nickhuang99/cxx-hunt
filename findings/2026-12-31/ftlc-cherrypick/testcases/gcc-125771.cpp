c++: Fix EH cleanup for partially split nested aggregate init [PR125771]

The regression is caused by a nested aggregate subobject that
contains both separately emitted non-constant-initialized members
and remaining constant-initialized members. If the non-constant
initialization of a subsequent member in the enclosing aggregate
throws an exception, both the cleanup for the inner
non-constant-initialized members and the cleanup for the entire
outer subobject are executed, resulting in double destruction.

For the test case in the original PR, the generated sequence is as follows:

        construct the constant-initialized part of a
        construct a.b.c
        enable cleanup for a.b.c
        enable cleanup for a.b
        throw
        disable cleanup for a.b
        disable cleanup for a.b.c

When the object at the current recursion level cannot be fully
split out, the cleanups for subobjects introduced within that level
should be disabled, preventing them from escaping to an outer level
and overlapping with the cleanup for the enclosing object.

This transforms the sequence into the following form:

        construct the constant-initialized part of a
        construct a.b.c
        enable cleanup for a.b.c
        disable cleanup for a.b.c
        enable cleanup for a.b
        throw
        disable cleanup for a.b

[Jason: edited testcase for separate tracking of ctors and dtors, added
array variant.]

        PR c++/125771

gcc/cp/ChangeLog:

        * typeck2.cc (disable_temp_cleanups_since): New function.
        (split_nonconstant_init_1): Disable recursive-level cleanups when
        the constructor is only partially split.

gcc/testsuite/ChangeLog:

        * g++.dg/eh/aggregate3.C: New test.

Signed-off-by: Wang Jinghao <zheng.xianyuwang@gmail.com>
Reviewed-by: Jason Merrill <jason@redhat.com>