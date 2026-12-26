// Differential test: FUN_0059c230 (0x0059C230) against the original code. __stdcall (bits, base, n), RET 12, EAX = the gathered bits. No calls, no globals.
// The bit array is a 1 KB mock block; the pointer argument points at its middle so negative bit numbers read inside the block. n: <= 0 (early exit), 1, 32, 33 and 2..40 are driven.
#include "lab.h"
#include "../../src/engine/FUN_0059c230.cpp"

LAB_TEST(0x0059C230, 75, FUN_0059c230) {
    typedef uint32_t(__stdcall * Fn)(const void*, int32_t, int32_t);
    const Fn original = (Fn)0x0059C230;
    alignas(16) uint8_t arr[1024];
    lab::Scene sc;
    sc.add(arr, sizeof arr);
    static const int32_t ns[] = {0, -1, -5, 1, 2, 31, 32, 33, 40};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arr, sizeof arr);
        if ((i % 7) == 3) std::memset(arr, 0xFF, sizeof arr);            // all bits set: every bit path taken
        const void* bits = arr + 512;
        const int32_t base = static_cast<int32_t>(c.rng.below(1024)) - 512;
        const int32_t n = (i % 3 == 0) ? ns[c.rng.below(sizeof ns / sizeof ns[0])] : static_cast<int32_t>(c.rng.below(41));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(bits, base, n); }, [&] { return h2::impl::FUN_0059c230(nullptr, nullptr, bits, base, n); });
    }
}
