// Differential test: CHM2Button_vf212 (0x00533D90) against the original code. Three chained virtual calls (slot 0 of this, slots 170 and 203 of the returned objects) are naked mocks that log
// their ECX AND the EAX they were entered with (so the log proves the preload thunks reproduce the original's EAX at each call) and that return either one of three mock objects or, for
// slots 170/203, their entry EAX unchanged (a callee that does not write EAX). Slot 0 always returns an object: returning its entry EAX (the vtable pointer) would make the original
// dereference code bytes. Direct call 0x00424330 mocked; global fixture 0x006A8C64 (g_pSysInterface) through tests/lab/sysif.h.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/CHM2Button_vf212.cpp"

namespace {
uint8_t* g_obj[3];
uint32_t __cdecl HObj(void* ecxv, uint32_t eaxIn, uint32_t id) {
    lab::rec(id, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    if (id != 0 && (r & 1)) return eaxIn;                                  // returns without writing EAX
    return (uint32_t)(uintptr_t)g_obj[(r >> 1) % 3];
}
__declspec(naked) void M0() {
    __asm {
        push 0
        push eax
        push ecx
        call HObj
        add esp, 12
        ret
    }
}
__declspec(naked) void M170() {
    __asm {
        push 170
        push eax
        push ecx
        call HObj
        add esp, 12
        ret
    }
}
__declspec(naked) void M203() {
    __asm {
        push 203
        push eax
        push ecx
        call HObj
        add esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x00533D90, 48, CHM2Button_vf212) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00533D90;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x00533DBA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(0, (void*)&M0);
    vtObj.set(170, (void*)&M170);
    vtObj.set(203, (void*)&M203);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t o0[0x100], o1[0x100], o2[0x100];
    g_obj[0] = o0; g_obj[1] = o1; g_obj[2] = o2;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o0, sizeof o0);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o0, sizeof o0);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(o0, 0, vtObj.slot);
        lab::putp(o1, 0, vtObj.slot);
        lab::putp(o2, 0, vtObj.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CHM2Button_vf212(self, nullptr); });
    }
}
