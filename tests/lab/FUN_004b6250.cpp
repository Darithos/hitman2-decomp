// Differential test: FUN_004b6250 (0x004B6250) against the original code. Register convention: ECX = out, EDX = acc, one stack argument = a float (RET 4).
// *out = *acc - __ftol(f * [0x0063BC20]); EAX = out. The real __ftol (0x005A145C) runs on both sides (not mocked): the float is driven with ordinary values, zero, negatives, huge values
// (ftol overflows to 0x80000000), infinities, quiet and signalling NaNs and denormals; out == acc is driven too. The x87 stack tag is compared after each case by Both().
#include "lab.h"
#include "../../src/engine/FUN_004b6250.cpp"

namespace {
__declspec(noinline) void Fnclex() { __asm { fnclex } }
uint32_t PickFloat(lab::Rng& r, int i) {
    static const uint32_t special[] = {0x00000000u, 0x80000000u, 0x3F800000u, 0xBF800000u, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x7F800001u, 0xFFA00000u,
                                       0x00000001u, 0x007FFFFFu, 0x4F000000u, 0xCF000000u, 0x7F7FFFFFu, 0x3F000000u, 0xBF000000u, 0x47000000u, 0x4B000000u};
    if (i % 3 == 0) return special[r.u32() % (sizeof special / sizeof special[0])];
    if (i % 3 == 1) { const float f = r.f(-5000.0f, 5000.0f); uint32_t u; memcpy(&u, &f, 4); return u; }
    return r.u32();
}
} // namespace

LAB_TEST(0x004B6250, 34, FUN_004b6250) {
    typedef void*(__fastcall * Fn)(void*, void*, uint32_t);       // ECX, EDX, then the stack (callee pops): the original's convention; the float is passed as its bits (a dword push)
    const Fn original = (Fn)0x004B6250;
    alignas(16) uint8_t blk[2][16];
    lab::Scene sc;
    for (auto& b : blk) sc.add(b, sizeof b);
    for (int i = 0; i < 6000; ++i) {
        for (auto& b : blk) lab::fill(c.rng, b, sizeof b);
        uint8_t* out = blk[0];
        uint8_t* acc = blk[1];
        if (i % 5 == 4) out = acc;
        const uint32_t f = PickFloat(c.rng, i);
        lab::Both(c, sc, c.rng.u32(), [&] { Fnclex(); return original(out, acc, f); }, [&] { Fnclex(); return h2::impl::FUN_004b6250(out, acc, f); });
    }
}
