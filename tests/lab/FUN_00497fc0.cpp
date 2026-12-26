// Differential test: FUN_00497FC0 (0x00497FC0, RET 4, x87) against the original code. ECX = dst, EDX = src (true register convention: typedef __fastcall(dst, src, float)).
//   __ftol 0x005A145C (site 0x00497FD0): NAKED mock, pops ST0 as a double, logs its exact bits (the FLD/FMUL chain at the live precision), returns a scripted EAX k.
//   dst and src are two different dword slots inside one block (and, every 5th case, the SAME slot, so the re-read of *src after the call matters: the mock rewrites *src before it
//   returns in one case out of four, which the original re-reads and a hoisted read would miss). Compared: EAX (= dst), the call log, the block.
//   x: random floats, +-0, NaN / inf / denormal patterns (quiet only), values that make x * const large. Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00497fc0.cpp"

namespace {
uint8_t* g_src = nullptr;   // the mock may rewrite *src (re-read check)
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145Cu, nullptr, lo, hi);
    const uint32_t r = lab::ret32();
    if (g_src && (r % 4) == 0) lab::put32(g_src, 0, lab::ret32());
    return r;
}
__declspec(naked) void Mftol() {
    __asm {
        sub  esp, 8
        fstp qword ptr [esp]
        push dword ptr [esp + 4]
        push dword ptr [esp + 4]
        call Hftol
        add  esp, 16
        ret
    }
}
} // namespace

LAB_TEST(0x00497FC0, 34, FUN_00497fc0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, float);
    const Fn original = (Fn)0x00497FC0;
    lab::CallMocks cm;
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x00497FD0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint8_t* const dst = blk + 4 * (c.rng.u32() % 8);
        uint8_t* const src = (i % 5 == 0) ? dst : blk + 32 + 4 * (c.rng.u32() % 8);
        g_src = src;
        uint32_t xb;
        if (i % 4 == 0) xb = lab::specialF32q(c.rng);
        else { const float f = c.rng.f(-5000.0f, 5000.0f); memcpy(&xb, &f, 4); }
        float x;
        memcpy(&x, &xb, 4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dst, src, x); }, [&] { return h2::impl::FUN_00497fc0(dst, src, x); });
    }
    g_src = nullptr;
}
