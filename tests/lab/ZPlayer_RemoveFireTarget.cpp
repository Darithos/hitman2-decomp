// Differential test: ZPlayer_RemoveFireTarget (0x0045ED70, __thiscall, no stack argument, plain RET) against the original code. Three virtual calls on the object stored at this+0xB36:
// vf5 (+0x14, no stack argument), vf13 (+0x34, one argument = 0), vf8 (+0x20, one argument = the vf13 result). Three candidate objects A/B/C with THREE DIFFERENT vtables (their slot mocks
// log different ids): the mocks of vf5 and vf13 sometimes re-point this+0xB36 at another object, so the test fails when the reimplementation re-reads [this+0xB36] at the wrong place or
// re-reads the vtable pointer for the last call (the original keeps the one read before vf13 in EDI). All slots are NAKED mocks that sometimes return WITHOUT writing EAX (entry EAX is
// logged: vf5 gets the vtable pointer, vf13 gets the vf5 result, vf8 gets the vf13 result), sometimes only AL, sometimes all of EAX; vf5 returns 0 in a share of the cases (early exit).
#include "lab.h"
#include "../../src/player/ZPlayer_RemoveFireTarget.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_objs[3] = {nullptr, nullptr, nullptr};

uint32_t Leak(uint32_t eaxIn, bool allowZero) {
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: case 1: return eaxIn;                                                      // returns without writing EAX
        case 2: case 3: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);             // only AL written
        case 4: return allowZero ? 0u : (lab::ret32() | 1u);                               // all of EAX, zero
        default: return lab::ret32();
    }
}
void MaybeRepoint() {
    const uint32_t r = lab::ret32();
    if (r & 4) lab::putp(g_self, 0xB36, g_objs[(r >> 3) % 3]);
}
uint32_t __cdecl H0(uint32_t slot, uint32_t eaxIn, void* self) {            // vf5
    lab::rec(slot, self, eaxIn);
    MaybeRepoint();
    return Leak(eaxIn, true);
}
uint32_t __cdecl H1(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {   // vf13 / vf8
    lab::rec(slot, self, a, eaxIn);
    if (slot % 100 == 13) MaybeRepoint();
    return Leak(eaxIn, false);
}
#define MOCK0(NAME, ID) __declspec(naked) void NAME() { __asm push ecx __asm push eax __asm push ID __asm call H0 __asm add esp, 12 __asm ret }
#define MOCK1(NAME, ID) __declspec(naked) void NAME() { __asm push dword ptr [esp + 4] __asm push ecx __asm push eax __asm push ID __asm call H1 __asm add esp, 16 __asm ret 4 }
MOCK0(M5A, 5)    MOCK1(M13A, 13)    MOCK1(M8A, 8)
MOCK0(M5B, 105)  MOCK1(M13B, 113)   MOCK1(M8B, 108)
MOCK0(M5C, 205)  MOCK1(M13C, 213)   MOCK1(M8C, 208)
} // namespace

LAB_TEST(0x0045ED70, 45, ZPlayer_RemoveFireTarget) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0045ED70;
    lab::MockVT vtA, vtB, vtC;
    vtA.set(5, (void*)&M5A); vtA.set(13, (void*)&M13A); vtA.set(8, (void*)&M8A);
    vtB.set(5, (void*)&M5B); vtB.set(13, (void*)&M13B); vtB.set(8, (void*)&M8B);
    vtC.set(5, (void*)&M5C); vtC.set(13, (void*)&M13C); vtC.set(8, (void*)&M8C);
    alignas(16) uint8_t self[0xB40];
    alignas(16) uint8_t oa[0x20], ob[0x20], oc[0x20];
    g_self = self;
    g_objs[0] = oa; g_objs[1] = ob; g_objs[2] = oc;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(oa, sizeof oa);
    sc.add(ob, sizeof ob);
    sc.add(oc, sizeof oc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, oa, sizeof oa);
        lab::fill(c.rng, ob, sizeof ob);
        lab::fill(c.rng, oc, sizeof oc);
        lab::putp(oa, 0, vtA.slot);
        lab::putp(ob, 0, vtB.slot);
        lab::putp(oc, 0, vtC.slot);
        lab::putp(self, 0xB36, g_objs[c.rng.below(3)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPlayer_RemoveFireTarget(self, nullptr); });
    }
}
