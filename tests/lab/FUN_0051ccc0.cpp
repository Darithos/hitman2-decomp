// Differential test: FUN_0051ccc0 (0x0051CCC0) against the original code. Global fixture: g_pSysInterface (0x006A8C64, a pointer) via lab::SysIf; the helper object (sys+0x1704) is an own block
// with a MockVT whose slot 11 (+0x2C, TWO stack arguments: id, 0, RET 8) is a NAKED mock that logs its entry EAX (must be the id [this+0xCD4]) and sometimes returns it unchanged, sometimes
// writes only AL (also 0), sometimes a full random EAX. The flag byte at +0x1090 is driven both ways (0 / non-zero) and compared after; the full EAX is compared.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_0051ccc0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written (maybe 0)
        case 2: return lab::ret32() & 0xFFFFFF00u;                                // AL = 0, upper bits random
        case 3: return 0u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H2(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a0, uint32_t a1) {
    lab::rec(slot, self, a0, a1, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M11() { __asm { push dword ptr [esp + 8]
                                       push dword ptr [esp + 8]
                                       push ecx
                                       push eax
                                       push 11
                                       call H2
                                       add  esp, 20
                                       ret  8 } }
} // namespace

LAB_TEST(0x0051CCC0, 51, FUN_0051ccc0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0051CCC0;
    lab::SysIf sys;
    lab::MockVT vt;
    vt.set(11, (void*)&M11);
    alignas(16) uint8_t helper[0x40];
    alignas(16) uint8_t self[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(helper, sizeof helper);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, helper, sizeof helper);
        lab::putp(helper, 0, vt.slot);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x1704, helper);
        if (c.rng.below(3) == 0) self[0x1090] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0051ccc0(self, nullptr); });
    }
}
