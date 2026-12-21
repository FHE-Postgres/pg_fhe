#pragma once

#include <cstddef>
#include <string>

namespace pgfhe {

// 2023 row format: serialized RelinKeys followed by a Ciphertext.
// Returns the serialized product. Throws on malformed input.
std::string legacy_mult(const char *data, size_t len, double factor);

}
