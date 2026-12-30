## Expected and Actual Behaviour

- **Expected**: For `%k = 0, 1, 2, 3`, the inner loop runs `4, 3, 2, 1` iterations, storing `[4, 3, 2, 1]` into `%out` and returning `%out[3] = 1`.
- **Actual**: `%arg0` is `0` for the single vectorized outer iteration, so `#map(%arg0) = 4 - 0 = 4` is used for all four lanes. `%1` becomes `dense<4> : vector<4xi32>`, the full mask writes `[4, 4, 4, 4]` into `%alloca`, and `@main` returns `4`.

End-to-end execution with `mlir-runner`:

