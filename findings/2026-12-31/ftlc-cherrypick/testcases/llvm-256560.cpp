This is the first test with the name `@load_mixed_scalar_vector_primitive_types` in `mlir/test/Dialect/SPIRV/Transforms/unify-aliased-resource.mlir`, cut down to the load of the `i64`. The test as it stands gives the same wrong indices. I ran both on the commit above.

## Expected behaviour

The function loads element `%i0` of a tight array of `i64`, which is 8 bytes at byte offset `8 * %i0`. In the array of `vector<4xf32>` these are the components `(%i0 % 2) * 2` and `(%i0 % 2) * 2 + 1` of the vector `%i0 / 2`.

## Actual behaviour

The pass reads the components `%i0 % 2` and `%i0 % 2 + 1` (types shortened):

