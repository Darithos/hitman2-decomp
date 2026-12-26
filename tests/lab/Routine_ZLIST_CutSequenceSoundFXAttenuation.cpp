// Differential test: Routine_ZLIST_CutSequenceSoundFXAttenuation (0x004974F0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) whose +0x98 object holds at +4 a mock
// object with a vtable. Slot 17 (RET 4, argument = the entry ECX) is a naked EAX pass-through that sometimes returns without writing EAX / writes only AL, so the full EAX proves the
// preload of ECX/EAX/EDX like the original. The direct call 0x00497FF0 is mocked (it logs ECX = the slot-17 result).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/Routine_ZLIST_CutSequenceSoundFXAttenuation.cpp"

namespace {
uint32_t __cdecl HV17_4974F0(void* ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t arg) {
    lab::rec(17, ecxv, arg, edxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX: the original's EAX = obj
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void MV17_4974F0() {                                                 // __thiscall(ecx, 1 stack arg), RET 4: HV17_4974F0(ecx, eax, edx, arg)
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call HV17_4974F0
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x004974F0, 36, Routine_ZLIST_CutSequenceSoundFXAttenuation) {
    typedef uint32_t(__thiscall * Fn)(void*);                                  // EAX = the slot-17 result (or the entry EAX when it writes nothing)
    const Fn original = (Fn)0x004974F0;
    lab::CallMocks cm;
    cm.mock(0x00497FF0, (void*)&lab::MockU32<0x00497FF0>::fn);                          // __thiscall, no stack args, result ignored by the caller
    cm.sites({0x0049750B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t objA[0x80];
    alignas(16) uint8_t objB[0x80];
    lab::MockVT vtA, vtB;
    vtA.set(17, (void*)&MV17_4974F0);
    vtB.set(17, (void*)&MV17_4974F0);
    lab::SysIf sys;                                                             // g_pSysInterface fixture (tests/lab/sysif.h)
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        const bool useB = c.rng.below(2) != 0;
        lab::putp(objA, 0, vtA.slot);
        lab::putp(objB, 0, vtB.slot);
        lab::putp(sys.engine, 4, useB ? (void*)objB : (void*)objA);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::Routine_ZLIST_CutSequenceSoundFXAttenuation(self, nullptr); });
    }
}
