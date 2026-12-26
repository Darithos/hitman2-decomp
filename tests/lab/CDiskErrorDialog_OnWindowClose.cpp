// Differential test: CDiskErrorDialog_OnWindowClose (0x00552410, __thiscall, two ignored stack arguments, RET 8) against the original code. Global g_pSysInterface (0x006A8C64) through the sysif
// fixture (engine object at +0x98). Direct calls mocked: 0x0041CD80 (__thiscall, no argument) at 0x0055241B, 0x00422260 (ignores ECX, returns one of two objects) at 0x0055242C, 0x0041CC70
// (__thiscall, one stack argument, RET 4) at 0x0055244E. The objects' slot 39 (+0x9C, two stack arguments) is a NAKED pass-through (logs entry EAX = obj and both arguments, returns entry EAX /
// only AL replaced / random) so a reimplementation without the preload fails the log. The final EAX is (0x0041CC70 result & 0xFFFFFF00), compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CDiskErrorDialog_OnWindowClose.cpp"

namespace {
uint32_t CDEW_Partial(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl CDEW_H(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(39, self, a, b, eaxIn);
    return CDEW_Partial(eaxIn);
}
__declspec(naked) void CDEW_Slot() { __asm { push dword ptr [esp + 8]
                                             push dword ptr [esp + 8]
                                             push ecx
                                             push eax
                                             call CDEW_H
                                             add  esp, 16
                                             ret  8 } }
} // namespace

LAB_TEST(0x00552410, 72, CDiskErrorDialog_OnWindowClose) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00552410;
    lab::MockVT vt;
    vt.set(39, (void*)&CDEW_Slot);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    lab::CallMocks cm;
    cm.mock(0x0041CD80, (void*)&lab::MockU32<0x0041CD80>::fn);
    cm.mock(0x00422260, (void*)&lab::MockPtr<0x00422260>::fn);
    cm.mock(0x0041CC70, (void*)&lab::MockU32<0x0041CC70, uint32_t>::fn);
    cm.sites({0x0055241B, 0x0055242C, 0x0055244E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_retPtrs = {objA, objB};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::CDiskErrorDialog_OnWindowClose(self, nullptr, a, b); });
    }
}
