// Differential test: ZGEOM_vf071 (0x0043E460) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h). The direct call 0x00424330 returns 0 about half of
// the time (full EAX = 0) or a random non-zero value. Virtual slot 72 of `this` (the call whose result is EAX) is a naked mock that sometimes returns its ENTRY EAX unchanged (= obj in
// the original) or writes only AL (callee-EAX), so the reimplementation must preload EAX like the original.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf071.cpp"

namespace {
uint32_t __cdecl H72(void* ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(72, ecxv, a, b, d);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    if (r & 2) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFF);   // writes only AL
    return lab::ret32();
}
__declspec(naked) void M72() {                                     // __thiscall(ecx, 3 stack args), RET 12: H72(ecx, eax, a, b, c)
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H72
        add  esp, 20
        ret  12
    }
}
}

LAB_TEST(0x0043E460, 54, ZGEOM_vf071) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043E460;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockZ<0x00424330, uint32_t>::fn);
    cm.sites({0x0043E474});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(72, (void*)&M72);
    alignas(16) uint8_t self[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        sys.fill(c.rng);
        const uint32_t ref = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref, a2, a3); }, [&] { return h2::impl::ZGEOM_vf071(self, nullptr, ref, a2, a3); });
    }
}
