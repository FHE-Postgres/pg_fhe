// Writes valid fuzz_ckks_mult inputs (factor 2.0 + 2023-format row) into the given directory.
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <seal/seal.h>

using namespace std;
using namespace seal;

int main(int argc, char **argv)
{
    if (argc != 2) {
        cerr << "usage: make_seeds <corpus-dir>\n";
        return 1;
    }
    EncryptionParameters params(scheme_type::ckks);
    params.set_poly_modulus_degree(8192);
    params.set_coeff_modulus(CoeffModulus::Create(8192, {50, 30, 50}));
    SEALContext context(params);
    KeyGenerator keygen(context);
    CKKSEncoder encoder(context);
    Encryptor encryptor(context, keygen.secret_key());
    Plaintext plain;
    encoder.encode(3.14159, pow(2.0, 30), plain);

    const pair<const char *, compr_mode_type> modes[] = {{"zstd", compr_mode_type::zstd}, {"none", compr_mode_type::none}};
    for (const auto &[name, mode] : modes) {
        stringstream row;
        keygen.create_relin_keys().save(row, mode);
        encryptor.encrypt_symmetric(plain).save(row, mode);
        double factor = 2.0;
        ofstream out(string(argv[1]) + "/seed_" + name, ios::binary);
        out.write(reinterpret_cast<const char *>(&factor), sizeof factor);
        out << row.rdbuf();
    }
    return 0;
}
