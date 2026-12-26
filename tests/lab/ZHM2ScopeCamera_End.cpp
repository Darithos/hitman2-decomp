// Differential test: ZHM2ScopeCamera_End (0x004F0AE0). __thiscall, no stack argument, plain RET. 0x00592AF0 (StopSound, __stdcall, one stack argument, RET 4, ECX ignored) is mocked at both sites
// with a random full-EAX result (the real one writes all of EAX from its first instruction); the original's second call re-reads this+0x92 (not +0x8E). The object at [g_pSysInterface+0x1704]
// has a NAKED pass-through mock in slot 5 (one stack argument = &global 0x0068C4CC, RET 4) that logs ECX, the argument and the entry EAX and sometimes returns the entry EAX unchanged / with only
// AL replaced: EAX at the call (0 when +0x8E == 0, else the second StopSound result) must be preloaded. g_pSysInterface (0x006A8C64) is a pointer fixture (lab::SysIf).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2ScopeCamera_End.cpp"

namespace {
uint32_t __cdecl se_H5(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(5, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void se_M5() { __asm { push dword ptr [esp + 4]
                                         push ecx
                                         push eax
                                         call se_H5
                                         add  esp, 12
                                         ret  4 } }
static uint32_t __stdcall se_Stop(uint32_t a) { lab::rec(0x00592AF0, nullptr, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x004F0AE0, 87, ZHM2ScopeCamera_End) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F0AE0;
    lab::CallMocks cm;
    cm.mock(0x00592AF0, (void*)&se_Stop);
    cm.sites({0x004F0AEE, 0x004F0B10});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT ovt;
    ovt.set(5, (void*)&se_M5);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, ovt.slot);
        lab::putp(sys.blk, 0x1704, obj);
        if (c.rng.u32() % 4 == 0) lab::put32(self, 0x92, 0);        // first block skipped
        if (c.rng.u32() % 4 == 0) lab::put32(self, 0x8E, 0);        // second block skipped
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2ScopeCamera_End(self, nullptr); });
    }
}
