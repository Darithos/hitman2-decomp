// Differential test: FUN_00504ad0 (0x00504AD0, ZExplosive helper) against the original code. Two virtual calls through the vtable pointer that is read ONCE into EDI: slot 9 (no stack
// argument) and slot 73 (three stack arguments, RET 0xC); both are NAKED mocks that log ECX, the EAX they were entered with and their arguments, and that return their entry EAX
// unchanged / with only AL replaced / a random value (so a missing preload thunk shows up in the log and in the result). The slot-9 mock sometimes swaps the object's vtable pointer
// for another table whose slot 73 is a trap (the original keeps using the vtable it cached in EDI: re-reading [this] would call the trap). The direct call 0x00424310 (__thiscall,
// one stack argument, RET 4) is mocked; the global g_pSysInterface (0x006A8C64) is a pointer fixture from sysif.h (the engine object at +0x98 is the receiver ECX).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00504ad0.cpp"

namespace {
lab::MockVT g_vtAlt;
bool g_swap = false;
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        default: return lab::ret32();                                             // all of EAX
    }
}
uint32_t __cdecl H9(void* self, uint32_t eaxIn) {
    lab::rec(9, self, eaxIn);
    if (g_swap) *(uint32_t*)self = (uint32_t)(uintptr_t)g_vtAlt.slot;
    return PartialEax(eaxIn);
}
uint32_t __cdecl H73(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(73, self, eaxIn, a1, a2, a3);
    return PartialEax(eaxIn);
}
__declspec(naked) void M9() {                  // __thiscall, no stack argument
    __asm {
        push eax
        push ecx
        call H9
        add  esp, 8
        ret
    }
}
__declspec(naked) void M73() {                 // __thiscall, three stack arguments, RET 0xC
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H73
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x00504AD0, 48, FUN_00504ad0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00504AD0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00504AEF});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&M9);
    vt.set(73, (void*)&M73);
    alignas(16) uint8_t self[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        g_swap = (c.rng.below(4) == 0);
        if ((i & 7) == 0) lab::put32(self, 0x48, 0xFFFFFFFFu);        // boundary: the word is zero-extended (0x0000FFFF), the upper half of the dword is junk
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00504ad0(self, nullptr); });
    }
}
