# Building and Installing
``` ./install.sh ```

# Settings
`pg_fhe.max_input_bytes` (superuser only, default `1MB`): inputs larger than this are rejected before deserialization.

# Fuzzing
Needs clang with libFuzzer.
```
cmake -S fuzz -B build-fuzz -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
cmake --build build-fuzz -j
mkdir -p corpus && build-fuzz/make_seeds corpus
build-fuzz/fuzz_ckks_mult -max_len=1048584 corpus
```
