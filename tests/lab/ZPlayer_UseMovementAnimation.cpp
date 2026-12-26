// Differential test: ZPlayer_UseMovementAnimation (0x0045D830, __thiscall, no stack argument, plain RET) against the original code. Two virtual calls through this's vtable, each with ONE stack
// argument (0): vf191 (+0x2FC) and, when AL of its answer is non-zero, vf190 (+0x2F8). Both slots are NAKED mocks that sometimes return WITHOUT writing EAX (the entry EAX is logged: vf191
// gets the vtable pointer, vf190 gets the vf191 result), sometimes write only AL, sometimes all of EAX; vf191's AL is zero in a share of the cases (early return: EAX = the callee's full EAX,
// bits 8..31 included). The full EAX is compared: AL = bit 5 of NOT(vf190 AL), the upper bits come from vf190's EAX.
#include "lab.h"
#include "../../src/player/ZPlayer_UseMovementAnimation.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: case 1: return eaxIn;                                                      // returns without writing EAX
        case 2: case 3: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);             // only AL written
        case 4: return lab::ret32() & 0xFFFFFF00u;                                         // AL == 0 with junk above
        case 5: return (lab::ret32() & 0xFFFFFF00u) | 0x20u;                               // AL with bit 5 set
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return Leak(eaxIn);
}
#define MOCK1(NAME, ID) __declspec(naked) void NAME() { __asm push dword ptr [esp + 4] __asm push ecx __asm push eax __asm push ID __asm call H1 __asm add esp, 16 __asm ret 4 }
MOCK1(M191, 191)
MOCK1(M190, 190)
} // namespace

LAB_TEST(0x0045D830, 40, ZPlayer_UseMovementAnimation) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0045D830;
    lab::MockVT vt;
    vt.set(191, (void*)&M191);
    vt.set(190, (void*)&M190);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPlayer_UseMovementAnimation(self, nullptr); });
    }
}
