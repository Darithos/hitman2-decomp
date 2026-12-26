// Differential test: FUN_00578bc0 (0x00578BC0): heap sift-up with a TRUE REGISTER convention (ECX = begin of an array of pointers, EDX = end, one ignored stack argument, RET 4), as called from 0x0057464B.
// The array holds pointers to records whose first dword is a SIGNED key (small values and extremes, so ties, signed vs unsigned and multi-level moves all happen); the appended pointer is [end-4].
// Compared: full EAX (the last parent index), the array and the records afterwards. n = 1 (no loop), n = 2.. 14 run. No calls, no globals.
#include "lab.h"
#include "../../src/engine/FUN_00578bc0.cpp"

LAB_TEST(0x00578BC0, 65, FUN_00578bc0) {
    typedef uint32_t(__fastcall * Fn)(void* ecx, void* edx, uint32_t stackArg);
    const Fn original = (Fn)0x00578BC0;
    alignas(16) uint32_t arr[16];
    alignas(16) int32_t recs[16][2];
    lab::Scene sc;
    sc.add(arr, sizeof arr);
    sc.add(recs, sizeof recs);
    static const int32_t ext[] = {0, 1, -1, 2, -2, 3, 0x7FFFFFFF, (int32_t)0x80000000, 5, -5};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, recs, sizeof recs);
        const uint32_t n = 1 + c.rng.u32() % 14;
        const bool wide = (c.rng.u32() & 3) == 0;
        for (int k = 0; k < 16; ++k) recs[k][0] = wide ? ext[c.rng.u32() % (sizeof ext / sizeof ext[0])] : (int32_t)(c.rng.u32() % 7) - 3;
        for (uint32_t k = 0; k < n; ++k) arr[k] = (uint32_t)(uintptr_t)&recs[c.rng.u32() % 16][0];
        if ((c.rng.u32() & 1) != 0) {                                    // make the appended key large so the climb goes several levels
            const uint32_t ki = (c.rng.u32() % 2) ? 0x7FFFFFFFu : 3u;
            recs[15][0] = (int32_t)ki;
            arr[n - 1] = (uint32_t)(uintptr_t)&recs[15][0];
        }
        const uint32_t stackArg = c.rng.u32();
        void* const end = &arr[n];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(arr, end, stackArg); }, [&] { return h2::impl::FUN_00578bc0(arr, end, stackArg); });
    }
}
