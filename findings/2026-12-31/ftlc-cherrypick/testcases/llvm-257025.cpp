---
name: f
body: |
  bb.0:
    successors: %bb.1, %bb.2
    liveins: $edi, $esi, $edx

    %0:gr32 = COPY $edi
    %1:gr32 = COPY $esi
    %2:gr32 = COPY $edx
    TEST32rr %0, %0, implicit-def $eflags
    %3:gr32 = COPY $eflags
    TEST32rr %1, %1, implicit-def $eflags
    %4:gr32 = COPY $eflags
    TEST32rr %2, %2, implicit-def $eflags
    JCC_1 %bb.2, 4, implicit $eflags
    JMP_1 %bb.1

  bb.1:
    successors: %bb.3

    $eflags = COPY %3
    JMP_1 %bb.3

  bb.2:
    successors: %bb.3

    $eflags = COPY %4
    JMP_1 %bb.3

  bb.3:
    liveins: $eflags

    %5:gr8 = SETCCr 4, implicit $eflags
    $al = COPY %5
    RET 0, $al
...
