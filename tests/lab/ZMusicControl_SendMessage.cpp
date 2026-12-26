// Differential test: ZMusicControl_SendMessage (0x004AA3B0, RET 8) against the original code. Global fixture: g_pSysInterface (0x006A8C64, lab::SysIf; the engine object at +0x98 is the
// receiver of 0x00424330). 0x00424330 (GeomRefToPtr thunk, __thiscall RET 4, logs ECX = engine and the reference read from this+0x122) is mocked and returns the target object
// or null. The target's vf70 (RET 12: a1, a2, 0) is a NAKED mock that, like a real callee, sometimes returns WITHOUT writing EAX (so EAX = the entry EAX = obj), sometimes only AL,
// sometimes all of EAX; the entry EAX is logged, so a missing preload in the reimplementation shows up in the call log. EAX is compared in full (0 on the null path).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZMusicControl_SendMessage.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }   // only AL written
        default: return lab::ret32();                                             // all of EAX
    }
}
uint32_t __cdecl H70(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(slot, self, a1, a2, a3, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M70() { __asm { push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push ecx
                                       push eax
                                       push 70
                                       call H70
                                       add  esp, 24
                                       ret  12 } }
} // namespace

LAB_TEST(0x004AA3B0, 53, ZMusicControl_SendMessage) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004AA3B0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x004AA3C3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(70, (void*)&M70);
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t obj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    lab::g_retPtrs = {obj, nullptr, obj};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZMusicControl_SendMessage(self, nullptr, a1, a2); });
    }
    lab::g_retPtrs.clear();
}
