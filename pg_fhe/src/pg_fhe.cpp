#include "ckks_ops.hpp"
#include <climits>
#include <string>

extern "C" {
    #include <postgres.h>
    #include <fmgr.h>
    #include <funcapi.h>
    #include <utils/builtins.h>
    #include <utils/guc.h>
}

#include "guard.hpp"

static int max_input_bytes = 1024 * 1024;

extern "C" {
    PG_MODULE_MAGIC; // Macro for info on Postgres Version

    void _PG_init(void) {
        DefineCustomIntVariable("pg_fhe.max_input_bytes",
                                "Largest bytea that pg_fhe functions will deserialize.",
                                NULL, &max_input_bytes, 1024 * 1024, 0, INT_MAX,
                                PGC_SUSET, GUC_UNIT_BYTE, NULL, NULL, NULL);
    }

    PG_FUNCTION_INFO_V1(ckks_mult);
    Datum ckks_mult(PG_FUNCTION_ARGS) {
        bytea *input = PG_GETARG_BYTEA_PP(0);
        float8 factor = PG_GETARG_FLOAT8(1);
        size_t input_size = VARSIZE_ANY_EXHDR(input);
        const char *input_data = VARDATA_ANY(input);

        if (input_size > (size_t) max_input_bytes)
            ereport(ERROR, (errcode(ERRCODE_PROGRAM_LIMIT_EXCEEDED),
                            errmsg("pg_fhe: input is %zu bytes, larger than pg_fhe.max_input_bytes (%d)",
                                   input_size, max_input_bytes)));

        return pgfhe_guard([&]() -> Datum {
            std::string out = pgfhe::legacy_mult(input_data, input_size, factor);
            bytea *result = (bytea *) palloc(VARHDRSZ + out.size());
            SET_VARSIZE(result, VARHDRSZ + out.size());
            memcpy(VARDATA(result), out.data(), out.size());
            PG_RETURN_BYTEA_P(result);
        });
    }
}
