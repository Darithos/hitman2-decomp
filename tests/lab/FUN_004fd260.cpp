// Differential test: FUN_004fd260 (0x004FD260) against the original code. __thiscall, two stack arguments (RET 8). 0x00506FB0 (__thiscall, two stack arguments, RET 8) is mocked and logs ECX and
// both arguments; the first argument is driven equal / different against the unaligned dword at this+0x265. On the equal path slot 58 of `this` (one stack argument = the address of the global
// string 0x0068CFBC, RET 4) is a NAKED pass-through mock that sometimes returns without writing EAX (its entry EAX, which must be the 0x00506FB0 result), sometimes writes only AL, sometimes all of
// EAX; the entry EAX and EDX (the vtable pointer) are logged. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004fd260.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }   // only AL written
        default: return lab::ret32();                                             // all of EAX
    }
}
uint32_t __cdecl H58(uint32_t eaxIn, uint32_t edxIn, void* self, uint32_t a) {
    lab::rec(58, self, a, eaxIn, edxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M58() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push edx
                                       push eax
                                       call H58
                                       add  esp, 16
                                       ret  4 } }
} // namespace

LAB_TEST(0x004FD260, 47, FUN_004fd260) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004FD260;
    lab::CallMocks cm;
    cm.mock(0x00506FB0, (void*)&lab::MockU32<0x00506FB0, uint32_t, uint32_t>::fn);
    cm.sites({0x004FD26E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(58, (void*)&M58);
    alignas(16) uint8_t self[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        uint32_t a = c.rng.u32();
        const uint32_t b = c.rng.u32();
        const uint32_t mode = c.rng.below(3);
        if (mode == 0) { memcpy(self + 0x265, &a, 4); }                                         // equal
        else if (mode == 1) { const uint32_t d = a ^ (1u << c.rng.below(32)); memcpy(self + 0x265, &d, 4); }   // differs in one bit
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::FUN_004fd260(self, nullptr, a, b); });
    }
}
