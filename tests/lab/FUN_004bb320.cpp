// Differential test: FUN_004bb320 (0x004BB320, __stdcall, one argument, RET 4, ECX not read) against the original code: 0 for 0x0A, 0x0D, 0x20, 0x09, else 1; EAX compared in full. The four
// whitespace values, their neighbours, values that equal one of them only in the low byte (the compare is 32-bit) and random values are driven.
#include "lab.h"
#include "../../src/engine/FUN_004bb320.cpp"

LAB_TEST(0x004BB320, 37, FUN_004bb320) {
    typedef uint32_t(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x004BB320;
    lab::Scene sc;
    static const uint32_t kV[] = {0x0A, 0x0D, 0x20, 0x09, 0x0B, 0x0C, 0x08, 0x0E, 0x1F, 0x21, 0x00, 0x30, 0x10A, 0x10D, 0x120, 0x109, 0x8000000A, 0xFFFFFFFF};
    for (int i = 0; i < 3000; ++i) {
        const uint32_t v = (i % 3 == 0) ? c.rng.u32() : kV[i % (sizeof kV / sizeof kV[0])];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(v); }, [&] { return h2::impl::FUN_004bb320(nullptr, nullptr, v); });
    }
}
