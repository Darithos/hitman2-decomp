// Differential test: ZAnimDefsList_UpdateEnd (0x004578C0, __thiscall, no argument, plain RET) against the original code. g_pSysInterface (0x006A8C64, declared as a pointer global to a
// 0x100-byte block) supplies the time at +0x38. The stamp at this+0xC equals it in about a third of the cases (EAX = the stamp, nothing written), otherwise this+4 becomes -1, this+0x10
// becomes time + 0x1000 (also near the 32-bit wrap) and EAX = this+0x10. EAX is compared in full, the object and the global block after the call.
// Not driven: the `this+0x10 == &stack temporary` alias (it cannot happen: the temporary is the callee's own `push ecx` slot).
#include "lab.h"
#include "../../src/engine/ZAnimDefsList_UpdateEnd.cpp"

LAB_TEST(0x004578C0, 52, ZAnimDefsList_UpdateEnd) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004578C0;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t sysb[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C64, sysb, sizeof sysb);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sysb, sizeof sysb);
        switch (c.rng.below(6)) {
            case 0: lab::put32(sysb, 0x38, 0xFFFFF000u); break;                         // time + 0x1000 wraps to 0
            case 1: lab::put32(sysb, 0x38, 0xFFFFFFFFu); break;
            default: break;
        }
        if (c.rng.below(3) == 0) lab::put32(self, 0xC, lab::get32(sysb, 0x38));
        else if (c.rng.below(4) == 0) lab::put32(self, 0xC, lab::get32(sysb, 0x38) + 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZAnimDefsList_UpdateEnd(self, nullptr); });
    }
}
