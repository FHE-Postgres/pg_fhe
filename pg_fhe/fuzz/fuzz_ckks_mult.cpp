#include "ckks_ops.hpp"

#include <cstdint>
#include <cstring>

// Input: 8-byte factor, then the bytea passed to ckks_mult.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    double factor;
    if (size < sizeof factor)
        return 0;
    memcpy(&factor, data, sizeof factor);
    try {
        pgfhe::legacy_mult(reinterpret_cast<const char *>(data) + sizeof factor, size - sizeof factor, factor);
    } catch (...) {
    }
    return 0;
}
