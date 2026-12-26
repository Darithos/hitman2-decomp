// Differential test: stristr (0x005B22E0, true register convention: ECX = hay, EDX = needle, no stack argument, plain RET) against the original code. The only call is 0x00619100, a CDECL
// helper with three stack arguments (p, needle, n) that returns 0 on a match: mocked (the call site is 0x005B2313), it logs its three arguments and returns 0 about one time in four.
// Strings: hay 0..11 bytes, needle 0..6 bytes (empty needle, needle longer than hay -> the signed `jl` exit, needle as long as hay -> exactly one probe), random alphabet. EAX is compared
// in full (the match pointer or 0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/stristr.cpp"

namespace {
uint32_t __cdecl M619100(const char* a, const char* b, uint32_t n) {
    lab::rec(0x00619100, nullptr, a, b, n);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? 0u : (r | 1u);
}
}

LAB_TEST(0x005B22E0, 82, stristr) {
    typedef uint32_t(__fastcall * Fn)(const char*, const char*);
    const Fn original = (Fn)0x005B22E0;
    lab::CallMocks cm;
    cm.mock(0x00619100, (void*)&M619100);
    cm.sites({0x005B2313});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) char hay[32];
    alignas(16) char nee[32];
    lab::Scene sc;
    sc.add(hay, sizeof hay);
    sc.add(nee, sizeof nee);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, hay, sizeof hay);
        lab::fill(c.rng, nee, sizeof nee);
        const uint32_t hl = c.rng.below(12);
        uint32_t nl = c.rng.below(7);
        if (i % 7 == 0) nl = hl;                                    // needle as long as hay
        if (i % 11 == 0) nl = (hl < 20) ? hl + 1 : hl;              // needle one longer than hay
        for (uint32_t k = 0; k < hl; ++k) hay[k] = (char)('a' + c.rng.below(3));
        hay[hl] = 0;
        for (uint32_t k = 0; k < nl; ++k) nee[k] = (char)('a' + c.rng.below(3));
        nee[nl] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(hay, nee); }, [&] { return h2::impl::stristr(hay, nee); });
    }
}
