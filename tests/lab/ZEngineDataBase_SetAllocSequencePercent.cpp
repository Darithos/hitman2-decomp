// Differential test: ZEngineDataBase_SetAllocSequencePercent (0x00422CF0) against the original code. x87 float function: the result (ST0) is compared as raw float bits, the stored
// field this+0xBAF (unaligned) through the post-state. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h) whose +0x170C is null or a mock object with vtable slot 130 (called with
// the result bits and two 0xFF7F0000). The step, the fraction (incl. NaN / inf / negative) and the old value (around the threshold `old + 0.002 < new`) are driven per case.
// Run the lab at FNLAB_PC=24, 53 and 64 (the live x87 precision control changes the intermediate rounding).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_SetAllocSequencePercent.cpp"

namespace {
uint32_t bitsOf(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
float fOf(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
}

LAB_TEST(0x00422CF0, 208, ZEngineDataBase_SetAllocSequencePercent) {
    typedef float(__thiscall * Fn)(void*, int, const char*, uint32_t);
    const Fn original = (Fn)0x00422CF0;
    static const float tab[7] = {0.0f, 0.2f, 0.4f, 0.8f, 0.9f, 0.95f, 1.0f};
    const float kInc = fOf(lab::get32((const void*)0x0063F56C, 0));
    lab::MockVT vtUi;
    vtUi.set(130, (void*)&lab::MockU32<130, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0xC00];
    alignas(16) uint8_t ui[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ui, sizeof ui);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ui, sizeof ui);
        lab::putp(ui, 0, vtUi.slot);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x170C, c.rng.below(4) ? (void*)ui : nullptr);
        const int step = (int)c.rng.below(7);
        uint32_t frac;
        switch (c.rng.below(6)) {
            case 0: frac = 0; break;
            case 1: frac = bitsOf(1.0f); break;
            case 2: frac = bitsOf(c.rng.f(0.0f, 1.0f)); break;
            case 3: frac = lab::specialF32(c.rng); break;
            case 4: frac = bitsOf(c.rng.f(-2.0f, 3.0f)); break;
            default: frac = bitsOf(c.rng.f(0.0f, 1.0f)); break;
        }
        // the old value: near the threshold (new - 0.002), random, special, or clearly negative
        const double expect = step == 6 ? 0.0 : (double)tab[step] + ((double)tab[step + 1] - (double)tab[step]) * (double)fOf(frac);
        uint32_t cur;
        switch (c.rng.below(6)) {
            case 0: cur = bitsOf((float)(expect - (double)kInc)); break;
            case 1: cur = bitsOf((float)(expect - (double)kInc) * 1.00001f); break;
            case 2: cur = bitsOf((float)(expect - (double)kInc) * 0.99999f); break;
            case 3: cur = bitsOf(c.rng.f(-1.0f, 1.5f)); break;
            case 4: cur = lab::specialF32(c.rng); break;
            default: cur = bitsOf(-1.0f); break;
        }
        lab::put32(self, 0xBAF, cur);
        lab::Both(c, sc, c.rng.u32(), [&] { return bitsOf(original(self, step, "x", frac)); }, [&] { return bitsOf(h2::impl::ZEngineDataBase_SetAllocSequencePercent(self, nullptr, step, "x", frac)); });
    }
}
