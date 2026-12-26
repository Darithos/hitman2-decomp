// Differential test: ZSoundAmbient_GetCurrentRoom (0x004AAD50). __thiscall without use of ECX, no stack argument, plain RET. Reads g_pSysInterface (0x006A8C64, pointer fixture lab::SysIf) three times,
// calls virtual slot 33 (+0x84, one stack argument 0, RET 4 assumed) of the object at sys+0x170C (a NAKED pass-through mock: logs entry EAX = sys, returns it / AL-replaced / random),
// 0x00424330 (ECX = [sys+0x98], one stack argument, RET 4; site 0x004AAD71) and 0x004355C0 (ECX = the previous result, no argument; site 0x004AAD78; returns 0 half of the time to drive the fallback
// [[sys+0x98]+0xAD8]). EAX = the room or the fallback dword in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSoundAmbient_GetCurrentRoom.cpp"

namespace {
uint32_t __cdecl snc_gr_H(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(33, ecxIn, eaxIn, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void snc_gr_M33() { __asm { push dword ptr [esp + 4]
                                              push ecx
                                              push eax
                                              call snc_gr_H
                                              add  esp, 12
                                              ret  4 } }
uint32_t __fastcall snc_gr_M4355C0(void* ecx, void*) {
    lab::rec(0x004355C0, ecx);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0u : (r | 2u);
}
} // namespace

LAB_TEST(0x004AAD50, 68, ZSoundAmbient_GetCurrentRoom) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004AAD50;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x004355C0, (void*)&snc_gr_M4355C0);
    cm.sites({0x004AAD71, 0x004AAD78});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t roomobj[0x40];                        // the object at sys+0x170C
    lab::MockVT vt;
    vt.set(33, (void*)&snc_gr_M33);                           // slot 33 (+0x84): one stack argument (RET 4)
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(roomobj, sizeof roomobj);
    sys.declare(sc);

    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, roomobj, sizeof roomobj);
        sys.fill(c.rng);
        lab::putp(roomobj, 0, vt.slot);
        lab::putp(sys.blk, 0x170C, roomobj);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self); },
                  [&] { return h2::impl::ZSoundAmbient_GetCurrentRoom(self, nullptr); });
    }
}
