I have run and verified this reproducer myself.

## Expected behaviour

This is a verifier bug: `vector.insert`'s verifier should reject the op as ill-typed. Position `[0]` of a `vector<2x1xf32>` holds a `vector<1xf32>`, not a `vector<64xf32>`.

## Actual behaviour

Plain `mlir-opt` accepts the op. `--canonicalize` crashes:

