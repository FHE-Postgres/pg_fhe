#include "ckks_ops.hpp"

#include <cmath>
#include <sstream>
#include <seal/seal.h>

using namespace std;
using namespace seal;

namespace pgfhe {

string legacy_mult(const char *data, size_t len, double factor)
{
    /* Set encryption params */
    EncryptionParameters params(scheme_type::ckks);
    size_t poly_modulus_degree = 8192;
    params.set_poly_modulus_degree(poly_modulus_degree);
    params.set_coeff_modulus(CoeffModulus::Create(poly_modulus_degree, {50, 30, 50}));
    SEALContext context(params);
    Evaluator evaluator(context);
    double scale = pow(2.0, 30);
    CKKSEncoder encoder(context);

    stringstream data_stream;
    data_stream.write(data, len);

    // Load relinearization keys and ciphertext
    RelinKeys rlk;
    Ciphertext encrypted;
    rlk.load(context, data_stream);
    encrypted.load(context, data_stream);

    // Compute ciphertext * factor
    Ciphertext encrypted_mult;
    Plaintext coeff;
    encoder.encode(factor, scale, coeff);
    evaluator.multiply_plain(encrypted, coeff, encrypted_mult);

    // Relinearize and Rescale
    evaluator.relinearize_inplace(encrypted_mult, rlk);
    evaluator.rescale_to_next_inplace(encrypted_mult);

    stringstream output_stream;
    encrypted_mult.save(output_stream);
    return output_stream.str();
}

}
