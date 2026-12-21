#pragma once

#include <exception>
#include <new>

// Runs body() and turns any C++ exception into a Postgres ERROR.
// ereport() longjmps, so it must only run after the C++ scope has unwound.
// Inside body(), avoid Postgres calls that can ERROR while C++ objects are alive (palloc is the exception).
template <class F>
Datum pgfhe_guard(F &&body)
{
    char msg[256] = {0};
    int code = ERRCODE_DATA_CORRUPTED;
    try {
        return body();
    } catch (const std::bad_alloc &) {
        code = ERRCODE_OUT_OF_MEMORY;
        strlcpy(msg, "out of memory", sizeof msg);
    } catch (const std::exception &e) {
        strlcpy(msg, e.what(), sizeof msg);
    } catch (...) {
        strlcpy(msg, "unknown C++ exception", sizeof msg);
    }
    ereport(ERROR, (errcode(code), errmsg("pg_fhe: %s", msg)));
    pg_unreachable();
}
