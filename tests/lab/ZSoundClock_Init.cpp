// Differential test: ZSoundClock_Init (0x004A60B0, __thiscall, (a1 unused, a2), RET 8) against the original code. GetValues 0x004A60F0 (__thiscall, ECX = this, ONE stack argument = a2, RET 4)
// is mocked by a custom function that logs ECX and the argument and, in some cases, REWRITES this+0x1F6 / +0x1EA / +0x1D6 (the original reads them only AFTER the call). [this+0x1F6] is
// zero in about half of the cases (the `mov eax,1` / `mov eax,[this+0x1EA]` choice). Slot 21 (call [vt+0x54], ONE stack argument = [this+0x1D6], RET 4) is a NAKED mock that logs ECX, the
// argument and its ENTRY EAX (= the argument itself) and sometimes returns WITHOUT writing EAX, sometimes only AL, sometimes all of EAX: EAX is compared in full. The two stores to
// this+0x1EE / +0x1F2 are compared through the post-state of the block.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSoundClock_Init.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | ((x % 3 == 0) ? 0u : (x & 0xFFu)); }   // only AL written
        default: { const uint32_t x = lab::ret32(); return (x % 3 == 0) ? 0u : x; }                                    // all of EAX
    }
}
uint32_t __cdecl H21(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(21, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M21() { __asm { push dword ptr [esp + 4]
                                       push eax
                                       push ecx
                                       call H21
                                       add  esp, 12
                                       ret  4 } }
uint32_t __fastcall MGetValues(void* self, void*, uint32_t a) {
    lab::rec(0x004A60F0u, self, a);
    const uint32_t r = lab::ret32();
    const uint32_t m = lab::ret32();
    if (m & 1) lab::put32(self, 0x1F6, (m & 8) ? 0u : lab::ret32());
    if (m & 2) lab::put32(self, 0x1EA, lab::ret32());
    if (m & 4) lab::put32(self, 0x1D6, lab::ret32());
    return r;
}
} // namespace

LAB_TEST(0x004A60B0, 64, ZSoundClock_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004A60B0;
    lab::CallMocks cm;
    cm.mock(0x004A60F0, (void*)&MGetValues);
    cm.sites({0x004A60B8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(21, (void*)&M21);
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(2) == 0) lab::put32(self, 0x1F6, 0);
        if (c.rng.below(8) == 0) lab::put32(self, 0x1EA, 0);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZSoundClock_Init(self, nullptr, a1, a2); });
    }
}
