// Differential test: ZBaseGeom_GetDynamicParent (0x005BF250, __thiscall, no stack argument, plain RET, EAX = an address or 0 on every path). Control dword [this+0x3C] bit 0x40000000 and the WORD
// at [this+0x5C] (its upper half is random: only the low word is tested) are driven to every combination. g_pSysInterface (0x006A8C64, through the .rdata cell 0x006643D8) uses the sysif fixture;
// the engine object at sys+0x98 holds, at +4, a table object whose vtable slot 19 (0x4C, no stack argument) is a MockU32 returning a random full EAX; the result base + word*0x70 - 0x70 is
// compared in full (a wrapping 32-bit sum). The call log shows ECX (= the table object).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZBaseGeom_GetDynamicParent.cpp"

LAB_TEST(0x005BF250, 57, ZBaseGeom_GetDynamicParent) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BF250;
    lab::SysIf sys;
    lab::MockVT tvt;
    tvt.set(19, (void*)&lab::MockU32<19>::fn);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t tab[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        sys.fill(c.rng);
        lab::putp(tab, 0, tvt.slot);
        lab::putp(sys.engine, 4, tab);
        uint32_t ctl = lab::get32(self, 0x3C);
        ctl = (c.rng.below(4) == 0) ? (ctl & ~0x40000000u) : (ctl | 0x40000000u);
        lab::put32(self, 0x3C, ctl);
        const uint32_t kind = c.rng.below(4);
        uint32_t w = lab::get32(self, 0x5C);
        if (kind == 0) w &= 0xFFFF0000u;                            // low word zero, upper half random
        else if (kind == 1) w = (w & 0xFFFF0000u) | 0xFFFFu;        // largest word
        else if (kind == 2) w = (w & 0xFFFF0000u) | 1u;
        lab::put32(self, 0x5C, w);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBaseGeom_GetDynamicParent(self, nullptr); });
    }
}
