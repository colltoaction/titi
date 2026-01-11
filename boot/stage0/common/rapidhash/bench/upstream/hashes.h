#include <stddef.h>
#include "rapidhash.h"
#include "specialized_hashes.h"

size_t rapidhash_wrapper(const void* src, size_t srcSize, void* dst, size_t dstCapacity, void* customPayload) {
    (void)dst; (void)dstCapacity; (void)customPayload;
    return (size_t) rapidhash(src, srcSize);
}

size_t rapidhash_spec_1024_wrapper(const void* src, size_t srcSize, void* dst, size_t dstCapacity, void* customPayload) {
    (void)srcSize; (void)dst; (void)dstCapacity; (void)customPayload;
    return (size_t) rapidhash_spec_1024(src);
}

#include "bhDisplay.h"
#define NB_HASHES 2
Bench_Entry const hashCandidates[NB_HASHES] = {
    { "rapidhash" , rapidhash_wrapper },
    { "rapidhash_spec_1024" , rapidhash_spec_1024_wrapper },
};
