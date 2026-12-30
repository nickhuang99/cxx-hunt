On `main`, the call marks all caller-saved SGPRs used, so `processFunctionBeforeFrameIndicesReplaced` shifts `LongBranchReservedReg` down to callee-saved `s[34:35]` and emits `s_getpc_b64 s[34:35]` without saving or restoring `s34`/`s35` in the prologue/epilogue. (The same reproducer with `amdgpu_gfx` on `amdgpu11.00-amd-amdpal` clobbers unsaved `s[4:5]`.)

</details>

<details>
<summary>AI-generated candidate patch &amp; verification notes (Gemini — based on 89831fa22979)</summary>

Following the design suggested by Christudasan Devadasan on #229427:
- Keep the late shift-down in `SIFrameLowering::processFunctionBeforeFrameIndicesReplaced` only for entry functions and leaf chain functions (matching the early returns in `determineCalleeSaves`).
- Handle `LongBranchReservedReg` for all other functions in `SIFrameLowering::determinePrologEpilogSGPRSaves` alongside `ReservedRegForExecCopy`:
  1. Prefer shifting to the lowest unused scratch SGPR pair (excluding `VCC`).
  2. Otherwise, shift to the lowest unused CSR pair (skipping `VCC`, any scratch `SGPRForEXECCopy`, and `RetAddrReg`) or keep the originally reserved CSR pair, and spill/restore it via `getVGPRSpillLaneOrTempRegister`.

Local verification (no AMD GPU hardware tested):
- AMDGPU Release+Assertions build: 0 warnings.
- `llvm-lit` on `CodeGen/AMDGPU` + `CodeGen/MIR/AMDGPU`: 5,540 tests discovered, 0 failures; `-verify-machineinstrs` clean on the new tests and updated `long-branch-return-address.mir`.
- Re-disassembling `LlvmLibcVecErffTest_InFloatRange::Run()` (checked on an earlier revision of this patch before rebasing onto `89831fa22979`) emitted `v_writelane_b32 v63, s98, 34` / `s99, 35` in the prologue and matching `v_readlane_b32` restores in the epilogue.

Known follow-ups / caveats for whoever adopts this:
- Because `findUnusedRegister` checks `MRI.isPhysRegUsed(Reg)` (which includes call clobbers), functions containing a call will spill a CSR pair even when an unallocated caller-saved pair exists (the long-branch scratch is never live across a call, so a long-branch-specific check using `isPhysRegUsed(Reg, /*SkipRegMaskTest=*/true)` could avoid that spill).
- Once `GCNPreRALongBranchReg` reserves a pair and no scratch pair is available, the CSR save is unconditional even if `BranchRelaxation` emits no long branch.
- This only covers the pre-RA `LongBranchReservedReg` path and does not touch the `SIInstrInfo::insertIndirectBranch` scavenger fallback (covered for return addresses by #252169 / #254362).

