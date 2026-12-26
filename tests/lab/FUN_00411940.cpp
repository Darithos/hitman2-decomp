// Differential test: FUN_00411940 (0x00411940) against the original code. The interface pointer at this+0x2A (unaligned) is null or points at a mock COM object whose slot 2 is a NAKED
// stdcall mock (ONE stack argument, popped by the callee) that logs ECX (= the vtable pointer in the original's calling pattern), the entry EAX (= the object) and the argument and,
// like real callees, sometimes returns WITHOUT writing EAX / only AL / all of EAX. Full EAX and the store of 0 at this+0x2A are compared.
#include "lab.h"
#include "../../src/engine/FUN_00411940.cpp"

namespace {
uint32_t __cdecl H2(void* ecxv, uint32_t eaxIn, void* arg) {
    lab::rec(2, ecxv, arg, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M2() { __asm { push dword ptr [esp + 4]
                                      push eax
                                      push ecx
                                      call H2
                                      add  esp, 12
                                      ret  4 } }
} // namespace

LAB_TEST(0x00411940, 25, FUN_00411940) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00411940;
    lab::MockVT vt;
    vt.set(2, (void*)&M2);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t com[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(com, sizeof com);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, com, sizeof com);
        lab::putp(com, 0, vt.slot);
        lab::putp(self, 0x2A, c.rng.below(3) == 0 ? nullptr : com);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00411940(self, nullptr); });
    }
}
